// src: RTTI CBreakable (vtable slot 198, +0x630, shared by CPhysBox and CPushable), schema CBreakable
//      (m_hPhysicsAttacker +0x708, m_flLastPhysicsInfluenceTime +0x70c), gpGlobals (CGlobalVarsBase, server_entities.h).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w189_breakable.h"

// ---- CBreakable (server.dll:0x844570, 186 B) ----
CBaseEntity* CBreakable::FUN_844570(float flDeltaTime)
{
    float flCurTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
    if (flCurTime - flDeltaTime > m_flLastPhysicsInfluenceTime)
        return nullptr;
    return EntityFromHandle(m_hPhysicsAttacker);
}
