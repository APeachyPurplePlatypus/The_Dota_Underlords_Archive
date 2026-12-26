// src: RTTI .?AVCSoundControllerImp@@ (client.dll:0x89a550, 169 B); public SDK game/shared/soundenvelope.cpp
//      CSoundControllerImp::SystemReset; g_pSoundEmitterSystem slot 15 StopSoundGuid (client_entities.h).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/client_entities.h"
#include "source2/server_sound_patch.h"

// client.dll:0x89a550 (169 B)
void CSoundControllerImp::SystemReset() {
    for (int i = m_soundList.Count() - 1; i >= 0; i--) {
        CSoundPatch* pNode = m_soundList[i];
        if (pNode->m_isPlaying) {
            SoundEventGuid_t* pGuid = reinterpret_cast<SoundEventGuid_t*>(&pNode->m_guid);
            if (pGuid->m_nGuid) {
                g_pSoundEmitterSystem->StopSoundGuid(*pGuid);
                pGuid->m_nGuid = 0;
                pNode->m_nReserved2c = -1;
            }
            pNode->m_isPlaying = 0;
        }
    }
    m_soundList.Purge();
    m_commandList.RemoveAll();
}
