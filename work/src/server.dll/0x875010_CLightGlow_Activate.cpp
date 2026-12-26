// src: RTTI CLightGlow (vtable slot 9 override); schema CLightGlow::m_nMaxDist (+0x644), m_nOuterMaxDist (+0x648);
//      str "env_lightglow maxdist too large (%d should be %d).\n", "env_lightglow outermaxdist too large (%d should be %d).\n"
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// The clamped distances are CNetworkVars (work/src/server.dll/include/networkvar.h).
// guess: Activate (slot 9; the base body at 0x7d06f0 receives the same argument).
#include "include/CLightGlow_nv.h"

// server.dll:0x875010 (180 B)
void CLightGlow::Activate(int nActivateType) {
    FUN_007d06f0(this, nActivateType);
    FUN_00806810(&m_Collision);

    if (m_nMaxDist > LIGHTGLOW_MAXDIST_MAX_VALUE) {
        Warning("env_lightglow maxdist too large (%d should be %d).\n", m_nMaxDist.Get(), LIGHTGLOW_MAXDIST_MAX_VALUE);
        m_nMaxDist = LIGHTGLOW_MAXDIST_MAX_VALUE;
    }

    if (m_nOuterMaxDist > LIGHTGLOW_OUTERMAXDIST_MAX_VALUE) {
        Warning("env_lightglow outermaxdist too large (%d should be %d).\n", m_nOuterMaxDist.Get(), LIGHTGLOW_OUTERMAXDIST_MAX_VALUE);
        m_nOuterMaxDist = LIGHTGLOW_OUTERMAXDIST_MAX_VALUE;
    }
}
