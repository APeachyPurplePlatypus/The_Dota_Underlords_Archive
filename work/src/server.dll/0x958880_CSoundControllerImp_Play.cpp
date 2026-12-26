// src: RTTI .?AVCSoundControllerImp@@ (vtable server.dll:0xf7c340 slot 2); public Source SDK 2013 game/shared/soundenvelope.cpp
//      CSoundControllerImp::Play. The recorded siblings SoundChangeVolume and ChangePitch name the two last steps.
#include "source2/sound_patch_change_volume.h"

// server.dll:0x958880, client.dll:0x89a190 (439 B)
void CSoundControllerImp::Play(CSoundPatch* pSound, float volume, float pitch, float flStartTime) {
    if (pSound) {
        pSound->m_shutdownTime = 0;
        if (pSound->m_isPlaying) {
            CommandClear(pSound);
        } else {
            m_soundList.AddToTail(pSound);
            pSound->StartSound(flStartTime);
        }
        pSound->ChangeVolume(volume, 0);
        pSound->ChangePitch(pitch, 0);
    }
}
