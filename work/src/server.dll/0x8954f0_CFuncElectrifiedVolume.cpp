// src: RTTI (.?AVCFuncElectrifiedVolume@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_func_electrified_volume.h);
//      reads server_func_brush_ent.h read-only.
// Reconstructed Source 2 server CFuncElectrifiedVolume method (1 RVA / 27 B):
//   UpdateOnRemove (0x8954f0, 27 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_func_electrified_volume.h"

// server.dll:0x8954f0 (27 B)
void CFuncElectrifiedVolume::UpdateOnRemove() {
    DestroyEffect();
    Server_ElectrifiedBaseUpdateOnRemove(this);
}
