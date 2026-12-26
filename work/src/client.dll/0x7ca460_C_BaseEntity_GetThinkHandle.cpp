// src: client.dll:0x7ca460 (239 B). m_hThink is the schema field C_BaseEntity::m_hThink (HTHINK); the
//      other think handles are kept in a table keyed by the context's string token, which is its own hash.
#include "../../include/source2/client_entities.h"
#include "../../include/source2/tier1/utlhashtable.h"
#include "../../include/source2/tier1_containers.h"
#include "../../include/source2/tier0_memalloc.h"

inline bool operator==(const CUtlStringToken& a, const CUtlStringToken& b) { return a.m_nHashCode == b.m_nHashCode; }

static const uint16_t INVALID_THINK_HANDLE = 0xffff; // guess: name

// client.dll:0x7ca460
uint16_t C_BaseEntity::GetThinkHandle(CUtlStringToken nContextToken) const {
    if (nContextToken.m_nHashCode == 0)
        return m_hThink;
    if (m_pContextThinks) {
        int idx = m_pContextThinks->DoLookup(nContextToken, nContextToken.m_nHashCode);
        if (idx != -1)
            return m_pContextThinks->m_table[idx].m_KV.m_Data;
    }
    return INVALID_THINK_HANDLE;
}
