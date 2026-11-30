#include "mj360_net_probe.h"

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#ifdef MJ360_HOST_TEST
#include "xsdk_host_shim.h"
#else
#include <xsdk/log.h>
#include <xsdk/net.h>

// XAM reads these before main when the title's first socket starts the network.
// These values are within the limits documented by xsdk (up to 232 each, 63 KB buffers).
const XsdkNetworkLimits xsdk_network_limits = {
    .stream_sockets = 64,
    .datagram_sockets = 16,
    .receive_kb = 63,
    .send_kb = 63,
};
#endif

#define PROBE_TIMEOUT_MS 1500
#define PROBE_PAYLOAD "Majong-PPSSPP360-AdHoc-socket-check"

static bool wait_readable(int fd, int timeout_ms) {
    struct pollfd item;
    memset(&item, 0, sizeof(item));
    item.fd = fd;
    item.events = POLLIN;

    int result;
    do {
        result = poll(&item, 1, timeout_ms);
    } while (result < 0 && errno == EINTR);

    if (result < 0) {
        xsdk_log_write("netprobe: poll() failed, errno=%d", errno);
        return false;
    }
    if (result == 0) {
        xsdk_log_write("netprobe: receive timed out after %d ms", timeout_ms);
        return false;
    }
    return (item.revents & POLLIN) != 0;
}

static bool probe_udp_loopback(void) {
    const char payload[] = PROBE_PAYLOAD;
    char reply[sizeof(payload)];
    struct sockaddr_in local;
    struct sockaddr_in destination;
    socklen_t address_length = (socklen_t)sizeof(local);
    int fd = -1;
    bool ok = false;

    memset(&local, 0, sizeof(local));
    memset(&destination, 0, sizeof(destination));
    memset(reply, 0, sizeof(reply));

    fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (fd < 0) {
        xsdk_log_write("netprobe: UDP socket() failed, errno=%d", errno);
        goto cleanup;
    }

    local.sin_family = AF_INET;
    local.sin_addr.s_addr = htonl(INADDR_ANY);
    local.sin_port = htons(0);
    if (bind(fd, (const struct sockaddr *)&local, sizeof(local)) != 0) {
        xsdk_log_write("netprobe: UDP bind() failed, errno=%d", errno);
        goto cleanup;
    }
    if (getsockname(fd, (struct sockaddr *)&local, &address_length) != 0) {
        xsdk_log_write("netprobe: UDP getsockname() failed, errno=%d", errno);
        goto cleanup;
    }

    destination.sin_family = AF_INET;
    destination.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    destination.sin_port = local.sin_port;

    const ssize_t sent = sendto(fd, payload, sizeof(payload), 0,
        (const struct sockaddr *)&destination, sizeof(destination));
    if (sent != (ssize_t)sizeof(payload)) {
        xsdk_log_write("netprobe: UDP sendto() failed/short, sent=%d errno=%d", (int)sent, errno);
        goto cleanup;
    }
    if (!wait_readable(fd, PROBE_TIMEOUT_MS))
        goto cleanup;

    const ssize_t received = recvfrom(fd, reply, sizeof(reply), 0, NULL, NULL);
    if (received != (ssize_t)sizeof(payload) || memcmp(payload, reply, sizeof(payload)) != 0) {
        xsdk_log_write("netprobe: UDP loopback payload mismatch, received=%d", (int)received);
        goto cleanup;
    }

    ok = true;
    xsdk_log_write("PASS: UDP loopback sendto/recvfrom");

cleanup:
    if (fd >= 0)
        close(fd);
    return ok;
}


// The xsdk documents that select()/fd_set cannot monitor descriptors >= 64,
// while poll() can. Hold stream sockets until a high descriptor is available,
// then exercise UDP receive readiness through poll() on that descriptor.
static bool probe_high_fd_poll(void) {
    enum { MAX_FILLER_SOCKETS = 63, XSDK_SELECT_LIMIT = 64 };
    int fillers[MAX_FILLER_SOCKETS];
    int filler_count = 0;
    int candidate = -1;
    int probe_fd = -1;
    bool ok = false;
    const char payload[] = "Majong360 high-fd poll";
    char reply[sizeof(payload)];
    struct sockaddr_in local;
    struct sockaddr_in destination;
    socklen_t address_length = (socklen_t)sizeof(local);

    for (int i = 0; i < MAX_FILLER_SOCKETS; ++i)
        fillers[i] = -1;
    memset(&local, 0, sizeof(local));
    memset(&destination, 0, sizeof(destination));
    memset(reply, 0, sizeof(reply));

    while (filler_count < MAX_FILLER_SOCKETS) {
        candidate = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (candidate < 0) {
            xsdk_log_write("netprobe: could not reserve descriptors for high-fd test, errno=%d", errno);
            goto cleanup;
        }
        if (candidate >= XSDK_SELECT_LIMIT) {
            close(candidate);
            candidate = -1;
            break;
        }
        fillers[filler_count++] = candidate;
        candidate = -1;
    }

    probe_fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (probe_fd < 0 || probe_fd < XSDK_SELECT_LIMIT) {
        xsdk_log_write("netprobe: unable to obtain UDP descriptor >= %d (fd=%d, errno=%d)",
            XSDK_SELECT_LIMIT, probe_fd, errno);
        goto cleanup;
    }

    local.sin_family = AF_INET;
    local.sin_addr.s_addr = htonl(INADDR_ANY);
    local.sin_port = htons(0);
    if (bind(probe_fd, (const struct sockaddr *)&local, sizeof(local)) != 0) {
        xsdk_log_write("netprobe: high-fd UDP bind() failed, errno=%d", errno);
        goto cleanup;
    }
    if (getsockname(probe_fd, (struct sockaddr *)&local, &address_length) != 0) {
        xsdk_log_write("netprobe: high-fd UDP getsockname() failed, errno=%d", errno);
        goto cleanup;
    }

    destination.sin_family = AF_INET;
    destination.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    destination.sin_port = local.sin_port;
    if (sendto(probe_fd, payload, sizeof(payload), 0,
            (const struct sockaddr *)&destination, sizeof(destination)) != (ssize_t)sizeof(payload)) {
        xsdk_log_write("netprobe: high-fd UDP sendto() failed, errno=%d", errno);
        goto cleanup;
    }
    if (!wait_readable(probe_fd, PROBE_TIMEOUT_MS))
        goto cleanup;

    const ssize_t received = recvfrom(probe_fd, reply, sizeof(reply), 0, NULL, NULL);
    if (received != (ssize_t)sizeof(payload) || memcmp(payload, reply, sizeof(payload)) != 0) {
        xsdk_log_write("netprobe: high-fd UDP payload mismatch, received=%d", (int)received);
        goto cleanup;
    }

    ok = true;
    xsdk_log_write("PASS: poll() receives UDP on high descriptor %d (>= %d)", probe_fd, XSDK_SELECT_LIMIT);

cleanup:
    if (probe_fd >= 0)
        close(probe_fd);
    if (candidate >= 0)
        close(candidate);
    for (int i = 0; i < filler_count; ++i) {
        if (fillers[i] >= 0)
            close(fillers[i]);
    }
    return ok;
}

static bool wait_connect_success(int fd, int timeout_ms) {
    struct pollfd item;
    memset(&item, 0, sizeof(item));
    item.fd = fd;
    item.events = POLLOUT;

    int ready;
    do {
        ready = poll(&item, 1, timeout_ms);
    } while (ready < 0 && errno == EINTR);

    if (ready <= 0) {
        xsdk_log_write("netprobe: non-blocking connect poll failed/timed out, result=%d errno=%d", ready, errno);
        return false;
    }

    if (item.revents & (POLLERR | POLLHUP | POLLNVAL)) {
        int socket_error = 0;
        socklen_t error_length = (socklen_t)sizeof(socket_error);
        if (getsockopt(fd, SOL_SOCKET, SO_ERROR, &socket_error, &error_length) == 0)
            xsdk_log_write("netprobe: non-blocking connect reported socket error=%d", socket_error);
        else
            xsdk_log_write("netprobe: getsockopt(SO_ERROR) failed, errno=%d", errno);
        return false;
    }

    if (!(item.revents & POLLOUT)) {
        xsdk_log_write("netprobe: non-blocking connect completed without POLLOUT (events=0x%04X)",
            (unsigned)item.revents);
        return false;
    }

    int socket_error = 0;
    socklen_t error_length = (socklen_t)sizeof(socket_error);
    if (getsockopt(fd, SOL_SOCKET, SO_ERROR, &socket_error, &error_length) != 0) {
        xsdk_log_write("netprobe: getsockopt(SO_ERROR) failed, errno=%d", errno);
        return false;
    }
    if (socket_error != 0) {
        xsdk_log_write("netprobe: connect failed, SO_ERROR=%d", socket_error);
        return false;
    }
    return true;
}

static bool probe_tcp_loopback(void) {
    const char request[] = "Majong360 TCP request";
    const char response[] = "Majong360 TCP response";
    char buffer[64];
    struct sockaddr_in server_address;
    socklen_t address_length = (socklen_t)sizeof(server_address);
    int server_fd = -1;
    int client_fd = -1;
    int accepted_fd = -1;
    bool ok = false;

    memset(&server_address, 0, sizeof(server_address));
    memset(buffer, 0, sizeof(buffer));

    server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_fd < 0) {
        xsdk_log_write("netprobe: TCP server socket() failed, errno=%d", errno);
        goto cleanup;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(0);
    if (bind(server_fd, (const struct sockaddr *)&server_address, sizeof(server_address)) != 0) {
        xsdk_log_write("netprobe: TCP bind() failed, errno=%d", errno);
        goto cleanup;
    }
    if (getsockname(server_fd, (struct sockaddr *)&server_address, &address_length) != 0) {
        xsdk_log_write("netprobe: TCP getsockname() failed, errno=%d", errno);
        goto cleanup;
    }
    if (listen(server_fd, 1) != 0) {
        xsdk_log_write("netprobe: TCP listen() failed, errno=%d", errno);
        goto cleanup;
    }

    client_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (client_fd < 0) {
        xsdk_log_write("netprobe: TCP client socket() failed, errno=%d", errno);
        goto cleanup;
    }

    // xsdk documents that loopback clients can connect to a listener bound to 0.0.0.0.
    server_address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    const int old_flags = fcntl(client_fd, F_GETFL, 0);
    if (old_flags < 0 || fcntl(client_fd, F_SETFL, old_flags | O_NONBLOCK) != 0) {
        xsdk_log_write("netprobe: TCP fcntl(O_NONBLOCK) failed, errno=%d", errno);
        goto cleanup;
    }
    const int connect_result = connect(client_fd, (const struct sockaddr *)&server_address, sizeof(server_address));
    if (connect_result != 0 && errno != EINPROGRESS && errno != EWOULDBLOCK) {
        xsdk_log_write("netprobe: TCP non-blocking connect() failed immediately, errno=%d", errno);
        goto cleanup;
    }
    if (!wait_connect_success(client_fd, PROBE_TIMEOUT_MS))
        goto cleanup;

    // Restore blocking mode for the short request/response exchange.
    if (fcntl(client_fd, F_SETFL, old_flags) != 0) {
        xsdk_log_write("netprobe: restoring TCP blocking mode failed, errno=%d", errno);
        goto cleanup;
    }

    accepted_fd = accept(server_fd, NULL, NULL);
    if (accepted_fd < 0) {
        xsdk_log_write("netprobe: TCP accept() failed, errno=%d", errno);
        goto cleanup;
    }

    if (send(client_fd, request, sizeof(request), 0) != (ssize_t)sizeof(request)) {
        xsdk_log_write("netprobe: TCP request send() failed, errno=%d", errno);
        goto cleanup;
    }
    if (!wait_readable(accepted_fd, PROBE_TIMEOUT_MS))
        goto cleanup;

    ssize_t received = recv(accepted_fd, buffer, sizeof(buffer), 0);
    if (received != (ssize_t)sizeof(request) || memcmp(buffer, request, sizeof(request)) != 0) {
        xsdk_log_write("netprobe: TCP request payload mismatch, received=%d", (int)received);
        goto cleanup;
    }

    memset(buffer, 0, sizeof(buffer));
    if (send(accepted_fd, response, sizeof(response), 0) != (ssize_t)sizeof(response)) {
        xsdk_log_write("netprobe: TCP response send() failed, errno=%d", errno);
        goto cleanup;
    }
    if (!wait_readable(client_fd, PROBE_TIMEOUT_MS))
        goto cleanup;

    received = recv(client_fd, buffer, sizeof(buffer), 0);
    if (received != (ssize_t)sizeof(response) || memcmp(buffer, response, sizeof(response)) != 0) {
        xsdk_log_write("netprobe: TCP response payload mismatch, received=%d", (int)received);
        goto cleanup;
    }

    ok = true;
    xsdk_log_write("PASS: TCP loopback connect/accept/send/recv");

cleanup:
    if (accepted_fd >= 0)
        close(accepted_fd);
    if (client_fd >= 0)
        close(client_fd);
    if (server_fd >= 0)
        close(server_fd);
    return ok;
}

int mj360_run_network_probe(void) {
    uint32_t link = 0;
    struct in_addr address;
    memset(&address, 0, sizeof(address));

    xsdk_log_write("Majong PPSSPP 360 network probe — v0.0.1-dev2");
    xsdk_log_write("This is a platform diagnostic, not the PPSSPP emulator.");

    const int link_result = xsdk_net_link(&link);
    if (link_result == 0)
        xsdk_log_write("XAM link flags: 0x%08X", (unsigned)link);
    else
        xsdk_log_write("WARNING: xsdk_net_link() returned %d", link_result);

    const int address_result = xsdk_net_address(&address);
    if (address_result == 0) {
        const unsigned char *b = (const unsigned char *)&address.s_addr;
        xsdk_log_write("Console IPv4: %u.%u.%u.%u", b[0], b[1], b[2], b[3]);
    } else {
        xsdk_log_write("WARNING: xsdk_net_address() returned %d", address_result);
    }

    const bool udp_ok = probe_udp_loopback();
    const bool high_fd_ok = probe_high_fd_poll();
    const bool tcp_ok = probe_tcp_loopback();
    xsdk_log_write("RESULT: UDP=%s HIGH_FD_POLL=%s TCP=%s",
        udp_ok ? "PASS" : "FAIL", high_fd_ok ? "PASS" : "FAIL", tcp_ok ? "PASS" : "FAIL");
    return (udp_ok && high_fd_ok && tcp_ok) ? 0 : 1;
}

int main(void) {
    return mj360_run_network_probe();
}
