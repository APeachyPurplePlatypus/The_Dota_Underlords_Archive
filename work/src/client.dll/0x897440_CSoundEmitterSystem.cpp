// src: RTTI (.?AVCSoundEmitterSystem@@ in client.dll:0x897440)
// Reconstructed CSoundEmitterSystem::LoadManifest.

#include "../../include/source2/client_sound_emitter_system.h"

void CSoundEmitterSystem::LoadManifest() {
    g_pSoundEmitterBase->AddSoundManifest(g_pSoundEmitterFS->GetManifestPath());
}
