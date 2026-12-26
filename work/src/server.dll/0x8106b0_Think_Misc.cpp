// src: RTTI (.?AVCCommentaryAuto@@, .?AVCPointPush@@, .?AVCLogicMeasureMovement@@ in server.dll);
//      schema (work/schemas/server.dll.json via include/w135_think_ents.h);
//      str ("PushThink" in the CPointPush datadesc at 0x8d6ec0).
// Reconstructed entity methods that schedule a think: CCommentaryAuto (0x8106b0, 104 B),
//   CPointPush (0x8d8230, 124 B), CLogicMeasureMovement (0x878360, 252 B and 0x878e20, 137 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/w135_think_ents.h"

// server.dll:0x8106b0 (104 B)
void CCommentaryAuto::FUN_008106b0(CEntityKeyValues* pKV) {
    CBaseEntity::Spawn(pKV);
    SetNextThink(static_cast<float>(static_cast<double>(!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 0.1), nullptr);
}

// server.dll:0x8d8230 (124 B)
void CPointPush::InputDisable(inputdata_t& inputdata) {
    (void)inputdata;
    m_bEnabled = false;
    SetThink(nullptr, 0.0f, nullptr, nullptr);
    SetNextThink(!gpGlobals ? 0.0f : gpGlobals->GetCurTime(), nullptr);
}

// server.dll:0x878e20 (137 B)
void CLogicMeasureMovement::FUN_00878e20() {
    SetThink(&FUN_008788c0, 0.0f, nullptr, nullptr);
    CGlobalVarsBase* pGlobals = gpGlobals;
    float flCurTime = !pGlobals ? 0.0f : pGlobals->GetCurTime();
    SetNextThink(flCurTime + gpGlobals->m_flTickInterval, nullptr);
}

// server.dll:0x878360 (252 B)
void CLogicMeasureMovement::FUN_00878360() {
    BaseSpawn();
    FUN_00878460(m_strMeasureTarget ? m_strMeasureTarget : "");
    FUN_00878590(m_strMeasureReference ? m_strMeasureReference : "");
    FUN_008786a0(m_target.m_pString ? m_target.m_pString : "");
    FUN_008787b0(m_strTargetReference ? m_strTargetReference : "");
    SetThink(&FUN_008788c0, 0.0f, nullptr, nullptr);
    CGlobalVarsBase* pGlobals = gpGlobals;
    float flCurTime = !pGlobals ? 0.0f : pGlobals->GetCurTime();
    SetNextThink(flCurTime + gpGlobals->m_flTickInterval, nullptr);
}
