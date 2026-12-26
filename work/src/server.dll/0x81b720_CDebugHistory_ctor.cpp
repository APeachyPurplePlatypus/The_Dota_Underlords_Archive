// src: RTTI (.?AVCDebugHistory@@, server.dll:0x81b720, 236 B)
// Reconstructed Source 2 CDebugHistory constructor using frozen source2/entity_handle_parts.h.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/entity_handle_parts.h"

class CBaseEntityDbg : public CEntityInstance {
public:
    CBaseEntityDbg();
    uint64_t m_aBaseEntityFields[(0x440 - sizeof(CEntityInstance)) / sizeof(uint64_t)];
};
static_assert(sizeof(CBaseEntityDbg) == 0x440, "CBaseEntityDbg size");

extern CEntityHandle g_hDebugHistory;

struct CDebugHistoryChannel {
    char m_szChannelText[0x3e800];
    char* m_pCursor;
    CDebugHistoryChannel() : m_pCursor(m_szChannelText) {}
};

class CDebugHistory : public CBaseEntityDbg {
public:
    CDebugHistory();

    CDebugHistoryChannel m_Channels[7];
    int32_t m_nCurrentChannel;
    int32_t m_nChannelReserved;
    char m_szEventHistory[0xfa0];
};
static_assert(offsetof(CDebugHistory, m_nCurrentChannel) == 0x1b5c78, "m_nCurrentChannel");
static_assert(offsetof(CDebugHistory, m_szEventHistory) == 0x1b5c80, "m_szEventHistory");

CDebugHistory::CDebugHistory() : m_nCurrentChannel(0) {
    if (!(m_pEntity->m_flags & 0x800u)) {
        SetHandlePartsFromEntity(g_hDebugHistory, this);
    }
    memset(m_szEventHistory, 0, sizeof(m_szEventHistory));
}
