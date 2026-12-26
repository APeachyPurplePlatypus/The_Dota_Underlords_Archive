// src: RTTI (.?AVCDCGGameMovement@@ in server.dll, vtable 0xe0a2b0); the functions are CGameMovement's (the macOS
//      build's CGameMovement vtable holds them; CDCGGameMovement overrides only the destructor).
// Reconstructed Source 2 server CGameMovement methods (3 RVAs / 391 B):
//   GetPlayerMins(bool) (0x39f390, 93 B), GetPlayerMaxs(bool) (0x39f3f0, 93 B),
//   FullLadderMove (0x855930, 205 B; vtable slot 42).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).
// 2026-11-29 (cl1): moved from the 10-slot stand-in class onto the full class of server_gamemovement.h.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_gamemovement.h"

// server.dll:0x39f390 (93 B, slot 8)
const Vector& CGameMovement::GetPlayerMins(bool ducked) const {
    if (ducked) {
        return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vDuckHullMin;
    }
    return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vHullMin;
}

// server.dll:0x39f3f0 (93 B, slot 9)
const Vector& CGameMovement::GetPlayerMaxs(bool ducked) const {
    if (ducked) {
        return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vDuckHullMax;
    }
    return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vHullMax;
}

// server.dll:0x855930 (205 B, slot 42)
void CGameMovement::FullLadderMove() {
    CheckWater();
    if (mv->m_nButtons & IN_JUMP) {
        CheckJumpButton();
    } else {
        mv->m_nOldButtons &= ~IN_JUMP;
    }
    Unk_40();

    VectorAdd(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);
    TryPlayerMove(nullptr, nullptr);
    VectorSubtract(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);
}
