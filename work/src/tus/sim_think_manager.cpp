// src: RTTI .?AVCSimThinkManager@@; vtable server.dll:0xe362a8 slots 0, 2 and 3; public Source SDK 2013 game/server/entitylist.cpp
#include <string.h>

#include "source2/sim_think_manager.h"

// server.dll:0x4037c0, client.dll:0x2c6490 (111 B)
void CSimThinkManager::Clear() {
    m_simThinkList.Purge();
    for (int i = 0; i < m_entinfoIndex.Count(); i++) {
        m_entinfoIndex[i] = 0xFFFF;
    }
}

// server.dll:0x403830, client.dll:0x2c6500 (148 B)
void CSimThinkManager::RemoveEntity(ISimThinkEntity* pEntity) {
    uint32_t nHandle = pEntity->GetRefEHandle().m_Index;
    RemoveEntinfoIndex((nHandle == CEntityHandle::INVALID_EHANDLE_INDEX) ? CEntityHandle::ENT_ENTRY_MASK
                                                                       : (nHandle & CEntityHandle::ENT_ENTRY_MASK));
}

// server.dll:0x4038d0, client.dll:0x2c65a0 (176 B)
bool CSimThinkManager::BuildThinkList(uint32_t* pBitVec, int32_t* pMinEnt, int32_t* pMaxEnt) {
    memset(pBitVec, 0, NUM_ENT_ENTRIES / 8);
    *pMinEnt = NUM_ENT_ENTRIES;
    *pMaxEnt = -1;
    int64_t nCount = m_simThinkList.Count();
    if (nCount > 0) {
        CSimThinkGlobalVars* pGlobals = g_pSimThinkGlobals;
        for (int64_t i = 0; i < nCount; ++i) {
            const simthinkentry_t& entry = m_simThinkList.Base()[i];
            if (entry.nextThinkTick <= pGlobals->m_nTickCount) {
                int nEnt = entry.entEntry.Get();
                pBitVec[nEnt >> 5] |= 1 << (nEnt & 31);
                if (nEnt < *pMinEnt) {
                    *pMinEnt = nEnt;
                }
                if (nEnt > *pMaxEnt) {
                    *pMaxEnt = nEnt;
                }
            }
        }
    }
    return *pMaxEnt >= 0;
}
