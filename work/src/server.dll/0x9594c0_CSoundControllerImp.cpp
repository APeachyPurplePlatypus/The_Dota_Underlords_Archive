// src: RTTI .?AVCSoundControllerImp@@ (vtable server.dll:0xf7c340 slots 9 and 11), str (the invalid sound event warning);
//      public Source SDK 2013 game/shared/soundenvelope.cpp CSoundControllerImp / CSoundPatch / CSoundEnvelope.
#include "source2/sound_patch_change_volume.h"

// server.dll:0x9594c0 (170 B)
void CSoundControllerImp::SoundDestroy(CSoundPatch* pSound) {
    if (pSound) {
        Shutdown(pSound);
        delete pSound;
    }
}

// server.dll:0x959590 (223 B)
void CSoundControllerImp::SoundChangeVolume(CSoundPatch* pSound, float volumeTarget, float deltaTime) {
    if (pSound) {
        pSound->ChangeVolume(volumeTarget, deltaTime);
    }
}
