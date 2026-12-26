// The soundscape system of the server and the entities that register with it.
// src: RTTI .?AVCSoundscapeSystem@@ (vtable server.dll:0xf770d8, slots 3, 18), .?AVCEnvSoundscape@@; public Source SDK
//      game/server/soundscape_system.cpp, soundscape.cpp.
// /GL group: every caller passes g_pSoundscapeSystem as `this`, and the link puts the global into GetSoundscapeIndex and
// AddSoundscapeEntity instead. InitGlobalSoundscapes (0x9610b0) is recorded in server_soundscape_spawngroup_rbtree.cpp.
#include "source2/server_env_soundscape.h"

// server.dll:0x95eaa0 (52 B)
void CEnvSoundscape::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);
    m_soundscapeIndex = g_pSoundscapeSystem->GetSoundscapeIndex(m_soundscapeName.String());
}

// server.dll:0x95eb20 (27 B)
void CEnvSoundscape::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);
    g_pSoundscapeSystem->AddSoundscapeEntity(this);
}

inline void CSoundscapeSystem::UpdateSoundscapeEntityIndices() {
    int nCount = m_soundscapeEntities.Count();
    for (int i = 0; i < nCount; i++) {
        CEnvSoundscape* pSoundscape = m_soundscapeEntities[i];
        if (pSoundscape)
            pSoundscape->m_soundscapeIndex = g_pSoundscapeSystem->GetSoundscapeIndex(pSoundscape->m_soundscapeName.String());
    }
}

// server.dll:0x9618d0 (40 B)
void CSoundscapeSystem::GameInit(const EventGameInit_t& msg) {
    InitGlobalSoundscapes();
    m_activeIndex = 0;
    m_nLastIndex = -1;
}

// server.dll:0x961e10 (282 B)
void CSoundscapeSystem::ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) {
    unsigned short i = m_ById.FindKey(msg.m_hSpawnGroup);
    if (i != m_ById.InvalidIndex()) {
        m_pCurrent = m_ById[i];
        m_nActiveCount = m_pCurrent->m_soundscapes.Count();
    } else {
        m_pCurrent = nullptr;
        m_nActiveCount = 0;
    }
    UpdateSoundscapeEntityIndices();
    UpdateSoundscapeClusters(msg.m_hSpawnGroup);
}

// server.dll:0x962720 (430 B)
int CSoundscapeSystem::GetSoundscapeIndex(const char* pName) {
    int nIndex = m_Table.m_soundscapes.GetStringID(pName);
    if (nIndex != -1)
        return nIndex;

    if (m_pCurrent) {
        nIndex = m_pCurrent->m_soundscapes.GetStringID(pName);
        if (nIndex != -1)
            return m_nSoundscapes + nIndex;
    }
    return -1;
}

// server.dll:0x9628d0 (383 B)
void CSoundscapeSystem::AddSoundscapeEntity(CEnvSoundscape* pSoundscape) {
    if (m_soundscapeEntities.Find(pSoundscape) != -1)
        return;

    int index = m_soundscapeEntities.Find(nullptr);
    if (index != -1)
        m_soundscapeEntities[index] = pSoundscape;
    else
        index = m_soundscapeEntities.AddToTail(pSoundscape);
    pSoundscape->m_soundscapeEntityListId = index + 1;
    m_bEntitiesChanged = true;
}
