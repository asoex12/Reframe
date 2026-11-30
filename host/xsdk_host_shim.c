#include "xsdk_host_shim.h"

#include <arpa/inet.h>
#include <stdarg.h>
#include <stdio.h>

int xsdk_net_link(uint32_t *link) {
    if (!link) return -1;
    *link = XSDK_NET_LINK_ACTIVE;
    return 0;
}

int xsdk_net_address(struct in_addr *address) {
    if (!address) return -1;
    return inet_pton(AF_INET, "127.0.0.1", address) == 1 ? 0 : -1;
}

void xsdk_log_write(const char *format, ...) {
    va_list args;
    va_start(args, format);
    vfprintf(stdout, format, args);
    fputc('\n', stdout);
    va_end(args);
}
