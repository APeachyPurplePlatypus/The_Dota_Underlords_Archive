// src: RTTI CStepSimulationManager - Resolve entity handles into output CUtlVector<CEntityInstance*> (server.dll:0x40d1c0, client.dll:0x2cc590)
#include <cstdint>
#include "source2/entity_common.h"
#include "source2/tier1/utlvector.h"

struct CEntityListChunkHolder {
    uint64_t m_headerFields[3];
    CEntityIdentity* m_pChunks[64];

    CBaseEntity* LookupByIndex(CEntityHandle h) const {
        int nChunk = static_cast<int32_t>(h.m_Index) >> 9;
        if (static_cast<uint32_t>(nChunk) > 0x3Fu)
            return nullptr;
        CEntityIdentity* pChunk = m_pChunks[nChunk];
        if (!pChunk)
            return nullptr;
        CEntityIdentity* pIdent = &pChunk[h.m_Index & 0x1FFu];
        if (!pIdent)
            return nullptr;
        return pIdent->m_pInstance;
    }
};

extern CEntityListChunkHolder* g_pGameEntitySystem;

class CStepSimulationManager {
public:
    uint64_t m_headerFields[4];
    CUtlVector<CEntityHandle> m_vecEntities;

    int CollectEntities(CUtlVector<CBaseEntity*>& out) {
        out.m_Size = 0;
        int nCount = m_vecEntities.Count();
        for (int i = 0; i < nCount; ++i) {
            CBaseEntity* pEnt = g_pGameEntitySystem->LookupByIndex(m_vecEntities[i]);
            if (pEnt)
                out.AddToTail(pEnt);
        }
        return out.Count();
    }
};

int ForceCollectEntities(CStepSimulationManager* p, CUtlVector<CBaseEntity*>& out) {
    return p->CollectEntities(out);
}
