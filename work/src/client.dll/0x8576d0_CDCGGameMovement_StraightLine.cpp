// src: RTTI (.?AVCDCGGameMovement@@ in client.dll, vtable 0xe57da8)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// 2026-11-29 (cl1): moved from a private 12-named-slot class onto the shared class header; every function is
// CGameMovement's (the macOS CGameMovement vtable holds them; CDCGGameMovement overrides only the destructor).
// Reconstructed Source 2 CGameMovement straight-line virtual methods (7 RVAs):
//   GetPlayerMins(bool) (0x761e20, 93 B), GetPlayerMaxs(bool) (0x761e80, 93 B),
//   GetPlayerMins() (0x857830, 169 B), GetPlayerMaxs() (0x8578e0, 169 B),
//   StartTrackPredictionErrors (0x8585d0, 47 B), FullLadderMove (0x85b5e0, 205 B; slot 42),
//   SetDuckedEyeOffset (0x860440, 222 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3 /fp:fast`)

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_gamemovement.h"

// client.dll:0x8585d0 (47 B)
void CGameMovement::StartTrackPredictionErrors(CBasePlayer* pPlayer) {
    if (!pPlayer->IsHLTV()) {
        player = pPlayer;
    }
}

// client.dll:0x761e20 (93 B)
const Vector& CGameMovement::GetPlayerMins(bool ducked) const {
    if (ducked) {
        return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vDuckHullMin;
    }
    return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vHullMin;
}

// client.dll:0x761e80 (93 B)
const Vector& CGameMovement::GetPlayerMaxs(bool ducked) const {
    if (ducked) {
        return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vDuckHullMax;
    }
    return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vHullMax;
}

// client.dll:0x857830 (169 B)
const Vector& CGameMovement::GetPlayerMins() const {
    if (player->GetObserverMode() != 0) {
        return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vObsHullMin;
    }
    if (player->m_Local.m_bDucked) {
        return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vDuckHullMin;
    }
    return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vHullMin;
}

// client.dll:0x8578e0 (169 B)
const Vector& CGameMovement::GetPlayerMaxs() const {
    if (player->GetObserverMode() != 0) {
        return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vObsHullMax;
    }
    if (player->m_Local.m_bDucked) {
        return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vDuckHullMax;
    }
    return (g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors)->m_vHullMax;
}

// client.dll:0x85b5e0 (205 B)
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

// client.dll:0x860440 (222 B)
void CGameMovement::SetDuckedEyeOffset(float duckFraction) {
    if (!player->IsAlive()) {
        return;
    }
    Vector vDuckHullMin = GetPlayerMins(true);
    Vector vStandHullMin = GetPlayerMins(false);
    float flMore = vDuckHullMin.z - vStandHullMin.z;

    Vector vDuckViewOffset = GetPlayerViewOffset(true);
    Vector vStandViewOffset = GetPlayerViewOffset(false);
    Vector vNewOffset = player->GetViewOffset();
    vNewOffset.z = ((vDuckViewOffset.z - flMore) * duckFraction) + (vStandViewOffset.z * (1.0f - duckFraction));
    player->SetViewOffset(vNewOffset);
}
