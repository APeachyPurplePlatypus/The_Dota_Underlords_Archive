// src: RTTI (.?AVCEnvMicrophone@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_microphone.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEnvMicrophone method (1 RVA / 27 B):
//   Activate (0x830a60, 27 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_microphone.h"

// server.dll:0x830a60 (27 B)
void CEnvMicrophone::Activate() {
    EnvMicrophoneDetail::BaseEntityActivate(this);
    ActivateImpl();
}
