// src: RTTI (.?AVCSoundEventEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_sound_event_entity.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CSoundEventEntity methods (2 RVAs / 369 B):
//   Save (0x95a210, 192 B), OnSave (0x95b0c0, 177 B).
// Compiler: MSVC 14.29.30148 (`--profile valve --toolset 14.29.30148`, canonical flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_sound_event_entity.h"

#include "source2/csave_block_ops.h"

// server.dll:0x95a210 (192 B)
int CSoundEventEntity::Save(ISaveFull& save) {
    datamap_t* map = GetDataDescMap();
    bool networked;
    if (m_pEntity->m_flags & 0x800u) {
        networked = (m_pEntity->m_flags & 0x40u) != 0;
    } else {
        uint32_t index = CBaseHandle::ENT_ENTRY_MASK;
        if (m_pEntity) {
            CBaseHandle handle(m_pEntity->m_EHandle);
            index = !handle.IsValid() ? CBaseHandle::ENT_ENTRY_MASK : handle.GetEntryIndex();
        }
        networked = index < 0x4000u;
    }
    save.SetNetworkedEntity(networked);
    int result = m_pEntity->Save(save);
    if (result)
        result = save.WriteAll(this, map);
    save.SetNetworkedEntity(false);
    m_flSavedElapsedTime = 0.0f;
    m_bSavedIsPlaying = false;
    return result;
}

// server.dll:0x95b0c0 (177 B)
void CSoundEventEntity::OnSave() {
    m_bSavedIsPlaying = false;
    m_flSavedElapsedTime = 0.0f;
    if (m_bSaveRestore &&
        g_pSoundEventEngine->IsSoundPlaying(m_nGUID) &&
        !g_pSoundEventTracker->IsSoundFinished(m_nGUID)) {
        ISoundEventAudioSystem* pAudio = g_pSoundEventEngine;
        uint32_t nGuid = m_nGUID;
        m_bSavedIsPlaying = true;
        m_flSavedElapsedTime = pAudio->GetSoundElapsedTime(nGuid);
    }
    Server_BaseEntityOnSave(this);
    CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
    CBaseEntity* pOwner = pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
    m_bRestoreInHierarchy = (pOwner != nullptr);
}
