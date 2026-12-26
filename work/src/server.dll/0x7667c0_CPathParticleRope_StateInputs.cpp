// src: RTTI CPathParticleRope; schema CPathParticleRope::m_nEffectState (+0x478);
//      str "InputStop", "InputStopEndCap", "InputDestroy" (datadesc input table, server.dll:0x763eeb)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// m_nEffectState is a CNetworkVar (work/src/server.dll/include/networkvar.h); the effect-state values are the
// shipped constants (names of the state enum unknown).
#include "include/CPathParticleRope.h"

// server.dll:0x7667c0 (72 B)
void CPathParticleRope::InputStop(inputdata_t& inputdata) {
    if (FUN_00b19590(this)) {
        m_nEffectState = 3;
    }
}

// server.dll:0x766810 (72 B)
void CPathParticleRope::InputStopEndCap(inputdata_t& inputdata) {
    if (FUN_00b19590(this)) {
        m_nEffectState = 5;
    }
}

// server.dll:0x766860 (72 B)
void CPathParticleRope::InputDestroy(inputdata_t& inputdata) {
    if (FUN_00b19590(this)) {
        m_nEffectState = 4;
    }
}
