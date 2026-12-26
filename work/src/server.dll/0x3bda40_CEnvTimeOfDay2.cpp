// src: RTTI (.?AVCEnvTimeOfDay2@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_time_of_day2.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEnvTimeOfDay2 method (1 RVA / 27 B):
//   Activate (0x3bda40, 27 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_env_time_of_day2.h"

// server.dll:0x3bda40 (27 B)
void CEnvTimeOfDay2::Activate(int32_t nActivateType) {
    EnvTimeOfDay2Detail::BaseEntityActivate(this, nActivateType);
    g_pActiveEnvTimeOfDay2 = this;
}
