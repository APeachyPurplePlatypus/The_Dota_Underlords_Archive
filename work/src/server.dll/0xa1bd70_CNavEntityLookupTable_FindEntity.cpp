// src: disasm (server.dll:0xa1bd70; CUtlHashtable lookup + g_pEntityList CHandle::Get in nav area near CNavObstacleEntity 0xa19950; caller 0x9f5081)
// src: guess - CNavEntityLookupTable and NavEntityEntry_t names inferred from CUtlHashtable<const void*, NavEntityEntry_t> layout and g_pEntityList handle resolution
#include "include/w184_dac_entity_lookup.h"
#include "source2/tier1/utlhashtable.h"

#include <stddef.h>
#include <stdint.h>

struct NavEntityEntry_t {
    CBaseHandle m_hEntity;
    int m_nFlags;
};

static_assert(sizeof(UtlHashtableEntry_t<const void*, NavEntityEntry_t>) == 20, "entry size");

class CNavEntityLookupTable {
public:
    virtual ~CNavEntityLookupTable();

    CBaseEntity* FindEntity(const void* pKey) const;

    CUtlHashtable<const void*, NavEntityEntry_t> m_Table; // +0x08
};

static_assert(offsetof(CNavEntityLookupTable, m_Table) == 0x08, "m_Table");

CBaseEntity* CNavEntityLookupTable::FindEntity(const void* pKey) const {
    uint32_t nHash = Mix32HashFunctor()(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pKey)));
    int nIdx = m_Table.LookupKey(pKey, nHash);
    if (nIdx == -1) {
        return nullptr;
    }
    return EntityFromHandle(m_Table.m_table.Base()[nIdx].m_KV.m_Data.m_hEntity);
}
