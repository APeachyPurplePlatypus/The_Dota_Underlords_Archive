// src: RTTI CDCGGameMovement : CGameMovement (server.dll vtable 0xe0a2b0, slots 11 / 12);
//      public Source SDK 2013 gamemovement.cpp CGameMovement::GetPlayerMins(void) / GetPlayerMaxs(void) and the
//      shareddefs.h VEC_* hull macros (g_pGameRules->GetViewVectors()->...).
// Recipe: --toolset 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "../../include/source2/server_gamemovement.h"

// Source SDK CBasePlayer::IsObserver() const { return (m_afPhysicsFlags & PFLAG_OBSERVER) != 0; } (PFLAG_OBSERVER = 1 << 3).
// The shared CBasePlayer declares only the virtual IsObserver (slot 503); the movement code tests the flag inline.
inline bool IsObserverFlagSet(const CBasePlayer* pPlayer)
{
    return (pPlayer->m_afPhysicsFlags & (1 << 3)) != 0;
}

// server.dll:0x851940 (154 B)
const Vector& CGameMovement::GetPlayerMins() const
{
    if (IsObserverFlagSet(player)) {
        return GetViewVectors()->m_vObsHullMin;
    }
    return player->m_Local.m_bDucked ? GetViewVectors()->m_vDuckHullMin : GetViewVectors()->m_vHullMin;
}

// server.dll:0x8519e0 (154 B)
const Vector& CGameMovement::GetPlayerMaxs() const
{
    if (IsObserverFlagSet(player)) {
        return GetViewVectors()->m_vObsHullMax;
    }
    return player->m_Local.m_bDucked ? GetViewVectors()->m_vDuckHullMax : GetViewVectors()->m_vHullMax;
}
