// src: RTTI CCommentaryAuto (vtable slot 123 = Think); schema CCommentaryAuto; CCommentarySystem
//      m_bCommentaryEnabledMidGame (+0x24, schema).
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w176_commentary_auto.h"

// server.dll:0x810720 (100 B)
void CCommentaryAuto::Think() {
    if (g_pCommentarySystem->m_bCommentaryEnabledMidGame) {
        m_OnCommentaryMidGame.FireOutput(nullptr, this);
    } else {
        m_OnCommentaryNewGame.FireOutput(nullptr, this);
    }
}
