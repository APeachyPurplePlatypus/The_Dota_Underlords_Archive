// src: RTTI .?AVCSoundControllerImp@@ (vtable client.dll:0xe9d510 slot 5, twin server.dll:0x959050); public Source SDK 2013
//      game/shared/soundenvelope.cpp CSoundControllerImp::Shutdown. The shipped function stops the patch again at the end.
#include "../../include/source2/client_entities.h"
#include "../../include/source2/server_sound_patch.h"

inline void CSoundPatch::Shutdown() {
    if (m_isPlaying) {
        SoundEventGuid_t* pGuid = reinterpret_cast<SoundEventGuid_t*>(&m_guid);
        if (pGuid->m_nGuid) {
            g_pSoundEmitterSystem->StopSoundGuid(*pGuid);
            pGuid->m_nGuid = 0;
            m_nReserved2c = -1;
        }
        m_isPlaying = 0;
    }
}

// client.dll:0x89a970 (230 B)
void CSoundControllerImp::Shutdown(CSoundPatch* pSound) {
    if (!pSound)
        return;
    pSound->Shutdown();
    CommandClear(pSound);
    m_soundList.FindAndRemove(pSound);
    pSound->Shutdown();
}
