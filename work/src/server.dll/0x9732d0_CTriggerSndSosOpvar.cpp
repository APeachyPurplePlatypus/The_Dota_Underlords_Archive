// src: RTTI (.?AVCTriggerSndSosOpvar@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_snd_sos_opvar.h);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CTriggerSndSosOpvar method (1 RVA / 27 B):
//   Spawn (0x9732d0, 27 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_snd_sos_opvar.h"

// server.dll:0x9732d0 (27 B)
void CTriggerSndSosOpvar::Spawn() {
    TriggerSndSosOpvarDetail::BaseTriggerSpawn(this);
    InitOpvar();
}
