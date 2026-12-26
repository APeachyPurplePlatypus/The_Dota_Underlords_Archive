// src: RTTI (.?AVCEnvSoundscape@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_soundscape.h);
//      str ("Found soundscape entity \"%s\" with no soundscape name.\n");
//      imp (tier0.dll!DevMsg);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEnvSoundscape method (1 RVA / 61 B):
//   Precache (0x95eae0, 61 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_soundscape.h"

// server.dll:0x95eae0 (61 B)
void CEnvSoundscape::Precache() {
    Server_SoundscapeBasePrecache(this);
    if (!m_soundscapeName.m_pString) {
        DevMsg("Found soundscape entity \"%s\" with no soundscape name.\n", Server_SoundscapeIdentityDebugName(m_pEntity));
    }
}
