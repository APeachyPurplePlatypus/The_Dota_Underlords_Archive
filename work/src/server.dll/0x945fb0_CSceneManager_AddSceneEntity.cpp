// src: RTTI (.?AV?$CGameSystemReallocatingFactory@VCSceneManager@@V1@@@ in server.dll);
//      public Source SDK game/server/sceneentity.cpp CSceneManager::AddSceneEntity (server.dll:0x945fb0, 456 B, 3 chunks)
//      and CSceneManager::AddQueuedSceneSound (server.dll:0x946670, 489 B, 3 chunks; guess: name).
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/server_entity_handle_list.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy

// src: disasm server.dll:0x946670 (0x8c B element pushed into CSceneManager::m_QueuedSceneSounds at +0x30)
struct QueuedSceneSound_t {
    QueuedSceneSound_t() {
        m_szSoundName[0] = '\0';
        m_flTime = 0.0f;
        m_nPriority = 75;
    }

    CHandle<CBaseEntity> m_hActor; // +0x00
    char m_szSoundName[128];       // +0x04
    int m_nPriority;               // +0x84
    float m_flTime;                // +0x88
};
static_assert(sizeof(QueuedSceneSound_t) == 0x8c, "QueuedSceneSound_t size");

// Mirrors work/include/source2/server_scene_manager.h (sizeof 0x48, inherits CBaseGameSystem 0x18)
// with the reconstructed QueuedSceneSound_t element type for m_QueuedSceneSounds.
class CSceneManager : public CBaseGameSystem {
public:
    void AddSceneEntity(CSceneEntity* pScene);
    void AddQueuedSceneSound(CBaseEntity* pActor, const char* pszSoundName, int nPriority, float flTime);

private:
    CUtlVector<CHandle<CSceneEntity>> m_ActiveScenes;      // +0x18
    CUtlVector<QueuedSceneSound_t> m_QueuedSceneSounds;    // +0x30
};
static_assert(sizeof(CSceneManager) == 0x48, "CSceneManager size");

// server.dll:0x945fb0 (456 B, 3 chunks)
void CSceneManager::AddSceneEntity(CSceneEntity* pScene) {
    CHandle<CSceneEntity> hScene;
    hScene.m_Index = HandleFromEntity(pScene).m_Index;
    if (m_ActiveScenes.Find(hScene) == m_ActiveScenes.InvalidIndex()) {
        m_ActiveScenes.AddToTail(hScene);
    }
}

// server.dll:0x946670 (489 B, 3 chunks)
void CSceneManager::AddQueuedSceneSound(CBaseEntity* pActor, const char* pszSoundName, int nPriority, float flTime) {
    QueuedSceneSound_t entry;
    if (pActor && pActor->m_pEntity) {
        CEntityIdentity* pId = pActor->m_pEntity;
        uint32_t nHandle = pId->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) - static_cast<int32_t>(pId->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX) ? CBaseHandle::ENT_ENTRY_MASK : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        entry.m_hActor.m_Index = (static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry;
    } else {
        entry.m_hActor.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    }
    _V_strncpy(entry.m_szSoundName, pszSoundName, sizeof(entry.m_szSoundName));
    entry.m_flTime = flTime;
    entry.m_nPriority = nPriority;
    m_QueuedSceneSounds.AddToTail(entry);
}
