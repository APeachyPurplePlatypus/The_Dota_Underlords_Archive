// src: client.dll:0xc19a00 (250 B), tier1 netadr.cpp netadr_t::ToString;
// str "loopback" / "broadcast" / "%i.%i.%i.%i" / "%i.%i.%i.%i:%i" / "unknown"; ntohs through the ws2_32 thunk.
// Area recipe: tier1 (14.29.30037, --profile valve, /fp:fast).
#include "include/w208_netadr.h"

// src: client.dll:0xc19a00; str "%i.%i.%i.%i:%i"
void netadr_t::ToString(char* pchBuffer, uint32_t unBufferSize, bool baseOnly) const {
    if (type == NA_LOOPBACK) {
        _V_strncpy(pchBuffer, "loopback", unBufferSize);
    } else if (type == NA_BROADCAST) {
        _V_strncpy(pchBuffer, "broadcast", unBufferSize);
    } else if (type == NA_IP) {
        if (baseOnly) {
            V_snprintf(pchBuffer, unBufferSize, "%i.%i.%i.%i", ip[0], ip[1], ip[2], ip[3]);
        } else {
            V_snprintf(pchBuffer, unBufferSize, "%i.%i.%i.%i:%i", ip[0], ip[1], ip[2], ip[3], ntohs(port));
        }
    } else {
        _V_strncpy(pchBuffer, "unknown", unBufferSize);
    }
}
