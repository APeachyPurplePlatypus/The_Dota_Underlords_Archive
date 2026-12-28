// The soundscape system of the server and the entities that register with it.
// src: RTTI .?AVCSoundscapeSystem@@ (vtable server.dll:0xf770d8, slots 3, 18), .?AVCEnvSoundscape@@; public Source SDK
//      game/server/soundscape_system.cpp, soundscape.cpp.
// /GL group: every caller passes g_pSoundscapeSystem as `this`, and the link puts the global into GetSoundscapeIndex and
// AddSoundscapeEntity instead. InitGlobalSoundscapes (0x9610b0) is recorded in server_soundscape_spawngroup_rbtree.cpp.
// GameShutdown and PostSpawnGroupUnload are real neighbours that do not match yet (work/notes/PARKED.md: ours keeps the
// constructor and destructor of SoundscapeInfo_t as calls); they have no row. They are the other users of the sound lists'
// RemoveAll, which the destructor calls.
#define SOURCE2_NO_GLOBAL_DELETE // the string table goes to the sized operator delete (server.dll:0x961a2d)
#include "source2/server_env_soundscape.h"
#include "source2/physics_game_system.h" // EventPostSpawnGroupUnload_t

// src: public Source SDK tier1/utldict.h; server.dll:0xa58060 and 0xa583b0 (Purge) for <int, unsigned short>. The
//      header only declares them.
template <class T, class I>
void CUtlDict<T, I>::RemoveAll() {
    I index = m_Elements.FirstInorder();
    while (index != m_Elements.InvalidIndex()) {
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(index)));
        index = m_Elements.NextInorder(index);
    }
    m_Elements.RemoveAll();
}

template <class T, class I>
void CUtlDict<T, I>::Purge() {
    I index = m_Elements.FirstInorder();
    while (index != m_Elements.InvalidIndex()) {
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(index)));
        index = m_Elements.NextInorder(index);
    }
    m_Elements.Purge();
}

CSoundscapeSystem::CSoundscapeSystem()
{
    m_ById.SetLessFunc(SoundscapeIdLess);
    m_nSoundscapes = 0;
    m_nActiveCount = 0;
    m_pCurrent = nullptr;
    m_activeIndex = 0;
    m_bEntitiesChanged = false;
    m_nLastIndex = -1;
}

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

// server.dll:0x961900 (706 B), real neighbour, does not match yet
void CSoundscapeSystem::GameShutdown(const EventGameShutdown_t& msg) {
    FOR_EACH_MAP(m_ById, i) { delete m_ById[i]; }
    m_ById.RemoveAll();
    m_Table.m_soundscapes.ClearStrings();
    m_Table.m_soundscapeSounds.RemoveAll();
    m_soundscapeEntities.RemoveAll();
    m_activeIndex = 0;
    m_nLastIndex = -1;
}

// server.dll:0x961be0 (557 B), real neighbour, does not match yet
void CSoundscapeSystem::PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) {
    unsigned short i = m_ById.FindKey(msg.m_hSpawnGroup);
    if (i == m_ById.InvalidIndex())
        return;

    if (m_pCurrent == m_ById[i]) {
        m_pCurrent = nullptr;
        m_nActiveCount = 0;
        UpdateSoundscapeEntityIndices();
        m_activeIndex = 0;
    }
    delete m_ById[i];
    m_ById.RemoveAt(i);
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

// server.dll:0x962d30 (331 B)
template CSoundscapeSystem* CGameSystemReallocatingFactory<CSoundscapeSystem>::CreateGameSystem();
