// src: RTTI (.?AVC_SoundscapeSystem@@ in client.dll:0x8083e0)
// Reconstructed C_SoundscapeSystem::GameInit (vtable slot 3).

#include "../../include/source2/client_soundscape_system.h"

void C_SoundscapeSystem::GameInit(const EventGameInit_t& msg) {
    if (!g_pCvarSndSoundMixer) {
        g_pCvarSndSoundMixer = g_pSoundscapeCVar->FindVar("snd_soundmixer");
    }
    if (!g_pCvarDspVolume) {
        g_pCvarDspVolume = g_pSoundscapeCVar->FindVar("dsp_volume");
    }
    ReloadSoundscapes();
}
