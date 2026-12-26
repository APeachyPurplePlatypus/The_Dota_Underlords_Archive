// src: RTTI CEnvProjectedTexture (vtable slot 9 override); schema CEnvProjectedTexture::m_bState (+0x63c),
//      m_bAlwaysUpdate (+0x63d); think function 0x8260f0
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// m_bState / m_bAlwaysUpdate are CNetworkVars (work/src/server.dll/include/networkvar.h); spawn flags 1 and 2 seed them.
// guess: Activate (slot 9, the base body at 0x7d06f0 is called with the same argument).
#include "include/CEnvProjectedTexture_nv.h"

// server.dll:0x825fd0 (288 B)
void CEnvProjectedTexture::Activate(int nActivateType) {
    m_bState = (m_spawnflags & 1) != 0;
    m_bAlwaysUpdate = (m_spawnflags & 2) != 0;
    SetThink(&FUN_008260f0, 0.0f, nullptr, nullptr);
    SetNextThink((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 0.1f, nullptr);
    FUN_007d06f0(this, nActivateType);
    FUN_00806810(&m_Collision);
}
