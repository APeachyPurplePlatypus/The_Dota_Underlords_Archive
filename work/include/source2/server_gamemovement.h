#pragma once
// src: RTTI .?AVCDCGGameMovement@@ / .?AVCGameMovement@@ / .?AVIGameMovement@@ (server.dll; CDCGGameMovement vtable
//      0xe0a2b0, 85 slots, same order as client.dll 0xe57da8; the one object is the statically initialised global at
//      server.dll:0x11f10b0, 0x950 bytes).
// Server build of the Source 2 game/shared/gamemovement.h declarations: server entity types from server_entities.h
// (CBasePlayer, ConVar, CViewVectors, g_pGameRules), the class text from gamemovement.h (shared with
// client_gamemovement.h). Until 2026-11-29 this file held a 10-named-slot stand-in (CMoveDataServer /
// IGameMovementServer / CDCGGameMovement with MoveSlotNN placeholders); cl1 replaced it with the full class.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern ConVar sv_airaccelerate; // src: str "sv_airaccelerate" (server.dll dyninit reference at 0x076a51, object 0x12864d0)

// ---- game rules view vectors (Source SDK game/shared/gamerules.h: GetViewVectors() / VEC_* macros) ----
inline const CViewVectors* GetViewVectors()
{
    return g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors;
}
#define VEC_VIEW (GetViewVectors()->m_vView)
#define VEC_DUCK_VIEW (GetViewVectors()->m_vDuckView)
#define VEC_HULL_MIN (GetViewVectors()->m_vHullMin)
#define VEC_HULL_MAX (GetViewVectors()->m_vHullMax)
#define VEC_DUCK_HULL_MIN (GetViewVectors()->m_vDuckHullMin)
#define VEC_DUCK_HULL_MAX (GetViewVectors()->m_vDuckHullMax)

#include "gamemovement.h"
