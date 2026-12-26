#pragma once
// src: RTTI (.?AVCLightQueryGameSystem@@, .?AVCBeam@@, .?AVCFuncCombineBarrier@@,
//            .?AVCScriptNavBlocker@@, .?AVCFuncNavBlocker@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFuncNavBlocker 0x648 [2 fields],
//              CScriptNavBlocker 0x658 [1 field], CBeam 0x6d8, CFuncCombineBarrier 0x6a0);
//      vtable slots: CLightQueryGameSystem slots 27/28 (0x3f1dd0), CBeam slot 7 Spawn (0x7f45c0),
//                    CFuncCombineBarrier slot 17 Activate (0x893e30), CScriptNavBlocker slot 17 Activate (0xa01c40);
//      reads light_query_game_system.h, server_env_beam.h, server_func_brush.h read-only.
// Honest per-class lifecycle rebinds replacing false-twin CDebugHistory::UpdateOnRemove bindings.

#include <stddef.h>
#include <stdint.h>

#include "light_query_game_system.h"
#include "server_env_beam.h"
#include "server_func_brush.h"

class CScriptNavBlockerOps;

void Server_LightQueryUpdateState(CLightQueryGameSystem* pSelf);         // src: server.dll:0x3f3bc0
void Server_LightQueryDispatch(CLightQueryGameSystem* pSelf);            // src: server.dll:0x3f3e90
void Server_BaseEntitySpawn(CBaseEntity* pSelf);                         // src: server.dll:0x7d94a0
void Server_BeamInitBounds(CBeam* pSelf);                                // src: server.dll:0x7f4480
void Server_BaseModelEntityActivate(CBaseModelEntity* pSelf);            // src: server.dll:0x703fa0
void Server_CombineBarrierBuildPhysics(CFuncCombineBarrier* pSelf);      // src: server.dll:0x894260
void Server_ScriptNavBlockerCreateObstacle(CScriptNavBlockerOps* pSelf); // src: server.dll:0xa01c60

// ---- CLightQueryGameSystemOps (inherits frozen CLightQueryGameSystem) ----
class CLightQueryGameSystemOps : public CLightQueryGameSystem {
public:
    void OnLightQueryUpdate(); // server.dll:0x3f1dd0 (27 B, vtable slots 27/28)
};
static_assert(sizeof(CLightQueryGameSystemOps) == sizeof(CLightQueryGameSystem), "CLightQueryGameSystemOps size");

// ---- CBeamOps (inherits frozen CBeam) ----
class CBeamOps : public CBeam {
public:
    void Spawn(); // server.dll:0x7f45c0 (27 B, vtable slot 7)
};
static_assert(sizeof(CBeamOps) == sizeof(CBeam), "CBeamOps size");

// ---- CFuncCombineBarrierOps (inherits frozen CFuncCombineBarrier) ----
class CFuncCombineBarrierOps : public CFuncCombineBarrier {
public:
    void Activate(); // server.dll:0x893e30 (27 B, vtable slot 17)
};
static_assert(sizeof(CFuncCombineBarrierOps) == sizeof(CFuncCombineBarrier), "CFuncCombineBarrierOps size");

// ---- CFuncNavBlockerOpsBase (schema server.dll.json: sizeof 0x648, 2 fields, base CBaseModelEntity 0x638) ----
class CFuncNavBlockerOpsBase : public CBaseModelEntity {
public:
    bool m_bDisabled;             // +0x638 (schema)
    int32_t m_nBlockedTeamNumber; // +0x63c (schema)
    void* m_pNavObstacle;         // +0x640 (verified in server.dll:0xa019be)
};
static_assert(offsetof(CFuncNavBlockerOpsBase, m_bDisabled) == 0x638, "CFuncNavBlockerOpsBase::m_bDisabled");
static_assert(offsetof(CFuncNavBlockerOpsBase, m_nBlockedTeamNumber) == 0x63c, "CFuncNavBlockerOpsBase::m_nBlockedTeamNumber");
static_assert(offsetof(CFuncNavBlockerOpsBase, m_pNavObstacle) == 0x640, "CFuncNavBlockerOpsBase::m_pNavObstacle");
static_assert(sizeof(CFuncNavBlockerOpsBase) == 0x648, "CFuncNavBlockerOpsBase size");

// ---- CScriptNavBlockerOps (schema server.dll.json: sizeof 0x658, 1 field, base CFuncNavBlocker 0x648) ----
class CScriptNavBlockerOps : public CFuncNavBlockerOpsBase {
public:
    void Activate(); // server.dll:0xa01c40 (27 B, vtable slot 17)

    Vector m_vExtent; // +0x648 (schema)
};
static_assert(offsetof(CScriptNavBlockerOps, m_vExtent) == 0x648, "CScriptNavBlockerOps::m_vExtent");
static_assert(sizeof(CScriptNavBlockerOps) == 0x658, "CScriptNavBlockerOps size");
