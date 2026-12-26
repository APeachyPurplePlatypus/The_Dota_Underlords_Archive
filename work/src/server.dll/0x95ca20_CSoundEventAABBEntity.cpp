// src: RTTI (.?AVCSoundEventAABBEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_sound_event_aabb_entity.h);
//      reads server_sound_event_entity.h read-only.
// Reconstructed Source 2 server CSoundEventAABBEntity method (1 RVA / 27 B):
//   Activate (0x95ca20, 27 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_sound_event_aabb_entity.h"

// server.dll:0x95ca20 (27 B)
void CSoundEventAABBEntity::Activate() {
    SoundEventAABBDetail::BaseSoundEventSpawn(this);
    UpdateAABBExtents();
}
