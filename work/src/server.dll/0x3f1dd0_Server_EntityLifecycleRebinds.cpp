// src: RTTI (.?AVCLightQueryGameSystem@@, .?AVCBeam@@, .?AVCFuncCombineBarrier@@,
//            .?AVCScriptNavBlocker@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFuncNavBlocker 0x648, CScriptNavBlocker 0x658,
//              CBeam 0x6d8, CFuncCombineBarrier 0x6a0).
// Honest per-class Track B rebinds for 4 functions previously false-twin bound to CDebugHistory::UpdateOnRemove:
//   0x3f1dd0 CLightQueryGameSystemOps::OnLightQueryUpdate (27 B, slots 27/28)
//   0x7f45c0 CBeamOps::Spawn (27 B, slot 7)
//   0x893e30 CFuncCombineBarrierOps::Activate (27 B, slot 17)
//   0xa01c40 CScriptNavBlocker::Activate (27 B, slot 17)
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "source2/server_entity_lifecycle_rebinds.h"

// server.dll:0x3f1dd0 (27 B)
void CLightQueryGameSystemOps::OnLightQueryUpdate() {
    Server_LightQueryUpdateState(this);
    Server_LightQueryDispatch(this);
}

// server.dll:0x7f45c0 (27 B)
void CBeamOps::Spawn() {
    Server_BaseEntitySpawn(this);
    Server_BeamInitBounds(this);
}

// server.dll:0x893e30 (27 B)
void CFuncCombineBarrierOps::Activate() {
    Server_BaseModelEntityActivate(this);
    Server_CombineBarrierBuildPhysics(this);
}

// server.dll:0xa01c40 (27 B)
void CScriptNavBlockerOps::Activate() {
    Server_BaseModelEntityActivate(this);
    Server_ScriptNavBlockerCreateObstacle(this);
}
