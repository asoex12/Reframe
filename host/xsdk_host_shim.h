#ifndef MJ360_XSDK_HOST_SHIM_H
#define MJ360_XSDK_HOST_SHIM_H

#include <stdint.h>
#include <netinet/in.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t stream_sockets;
    uint8_t datagram_sockets;
    uint8_t receive_kb;
    uint8_t send_kb;
} XsdkNetworkLimits;

enum { XSDK_NET_LINK_ACTIVE = 0x01 };

int xsdk_net_link(uint32_t *link);
int xsdk_net_address(struct in_addr *address);
void xsdk_log_write(const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif
