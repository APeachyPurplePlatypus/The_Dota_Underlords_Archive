// src: server.dll:0xbf53c0 (291 B), tier1 netadr.cpp netadr_t::ToString(bool) (rotating static buffers);
// str "loopback" / "broadcast" / "%i.%i.%i.%i" / "%i.%i.%i.%i:%i" / "unknown"; ntohs through the ws2_32 thunk.
// The buffer overload is defined in this translation unit and inlined, as in the shipped code (no separate
// copy of it exists in server.dll).
// Area recipe: tier1 (14.29.30037, --profile valve, /fp:fast).
#include "include/w208_netadr.h"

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

// src: server.dll:0xbf53c0
const char* netadr_t::ToString(bool baseOnly) const {
    // Select a static buffer
    static char s[4][64];
    static int slot = 0;
    int useSlot = (slot++) % 4;

    // Render into it
    ToString(s[useSlot], sizeof(s[0]), baseOnly);

    // Pray the caller uses it before it gets clobbered
    return s[useSlot];
}
