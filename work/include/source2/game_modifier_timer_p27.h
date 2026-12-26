#pragma once
// src: schema (work/schemas/server.dll.json: CDAC_Modifier 0x840, m_flDuration +0x50, m_flDieTime +0x54);
//      verified against server.dll:0x2a3870 (6ch 182 B) via /GL + /LTCG.
// Standalone Source 2 server modifier duration helper header
// (reads frozen dac_modifier.h & server_entities.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero pad virtuals, zero disguised filler arrays).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/dac_modifier.h"
#include "source2/server_entities.h"

extern void* g_pModifierGameRules;                                                  // src: server.dll:0x12b5fc0
extern void NotifyModifierDurationChanged(void* pGameRules, CDAC_Modifier* pMod);   // src: server.dll:0x1b48b0

// CDAC_Modifier::SetDuration (slot 74, base body server.dll:0x2a3870) is defined in work/src/tus/game_modifier_timer_p27.cpp;
// it tests slot 5 ShouldReplicateToClient before notifying the game rules (declared in dac_modifier.h).
