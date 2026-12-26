// src: RTTI CBasePlayer (server.dll vtable slots 416 / 417, shared with CBaseMultiplayerPlayer and CDACPlayer);
//      public Source SDK 2013 player.cpp CBasePlayer::GetPlayerMins / GetPlayerMaxs and the shareddefs.h VEC_* macros.
// Recipe: --toolset 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "../../include/source2/server_entities.h"

// Source SDK game_shared: the view vectors of the active game rules, or the defaults before the rules exist.
inline const CViewVectors* GetViewVectors()
{
    if (g_pGameRules) {
        return g_pGameRules->GetViewVectors();
    }
    return &g_DefaultViewVectors;
}

// Source SDK CBasePlayer::IsObserver() const { return (m_afPhysicsFlags & PFLAG_OBSERVER) != 0; } (PFLAG_OBSERVER = 1 << 3).
// The shared CBasePlayer declares only the virtual IsObserver (slot 503); this code tests the flag inline.
inline bool IsObserverFlagSet(const CBasePlayer* pPlayer)
{
    return (pPlayer->m_afPhysicsFlags & (1 << 3)) != 0;
}

// server.dll:0x7eb310 (230 B)
const Vector CBasePlayer::GetPlayerMins() const
{
    if (IsObserverFlagSet(this)) {
        return GetViewVectors()->m_vObsHullMin;
    } else {
        if (m_fFlags & 2) { // FL_DUCKING
            return GetViewVectors()->m_vDuckHullMin;
        } else {
            return GetViewVectors()->m_vHullMin;
        }
    }
}

// server.dll:0x7eb400 (230 B)
const Vector CBasePlayer::GetPlayerMaxs() const
{
    if (IsObserverFlagSet(this)) {
        return GetViewVectors()->m_vObsHullMax;
    } else {
        if (m_fFlags & 2) { // FL_DUCKING
            return GetViewVectors()->m_vDuckHullMax;
        } else {
            return GetViewVectors()->m_vHullMax;
        }
    }
}
