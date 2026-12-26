// src: RTTI (.?AVCFuncWall@@, .?AVCFuncWallToggle@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_func_wall_toggle.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CFuncWallToggle method (1 RVA / 49 B):
//   Spawn (0x7f5fb0, 49 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_func_wall_toggle.h"

// server.dll:0x7f5fb0 (49 B)
void CFuncWallToggle::Spawn(CEntityKeyValues* pKV) {
    FuncWallToggleDetail::FuncWallSpawn(this, pKV);
    if (m_spawnflags & 1u) {
        TurnOff();
    }
    FuncWallToggleDetail::EntitySetMoveType(this, 7, 0);
}
