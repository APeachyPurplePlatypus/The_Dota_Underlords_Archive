// src: RTTI (.?AVCMultiplayRules@@ in server.dll);
//      reads frozen server_entities.h read-only.
// Reconstructed Source 2 server MultiplayRules method (1 RVA / 171 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, 0 /d2*).

#include "source2/server_gc_scene_phys_ops.h"

using namespace ServerGCRulesDetail;

static inline float ReadGlobalCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    if (!pGlobals->m_bTimeValid && !pGlobals->m_bInSimulation && pGlobals->m_pfnInit) {
        pGlobals->m_pfnInit(1);
    }
    return pGlobals->m_flCurTime;
}

// server.dll:0x89a9d0 (171 B) - CMultiplayRules::FlWeaponRespawnTime
float CMultiplayRulesOps::FlWeaponRespawnTime(CBaseCombatWeapon* pWeapon) {
    if (g_pConVar_RespawnImmediate->m_nValue > 0 && (pWeapon->GetWeaponFlags() & 8) == 0) {
        return ReadGlobalCurTime();
    }
    return ReadGlobalCurTime() + 20.0f;
}
