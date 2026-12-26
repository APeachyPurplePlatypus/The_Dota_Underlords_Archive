#pragma once
// src: RTTI .?AVCDAC_ParticleManager@@ (object in server.dll:0x11f6960), call sites of server.dll:0x723500 / 0x2a2d00 /
//      0x759bd0 / 0x2b65f0 / 0x2b1cd0.
// Callees used by CDAC_Modifier hooks next to the inline entity-handle lookups (w189_dac_modifier_calls.h on
// w174_dac_entity_lookup.h, w189_dac_modifier_calls_w184.h on w184_dac_entity_lookup.h).
// Names are unknown, so they are declared as FUN_<rva> with the argument types the call sites show.

#include <math.h>

#include "../../../include/source2/server_entities.h"
#include "../../../include/source2/dac_modifier.h"

class CDAC_ParticleManager;
extern CDAC_ParticleManager* g_pDACParticleManager; // src: server.dll:0x11f6960

// server.dll:0x723500: sets control point nControlPoint of particle nIndex to *pvecValue (rcx = particle manager).
void FUN_723500(CDAC_ParticleManager* pManager, int nIndex, int nControlPoint, const Vector* pvecValue);

// server.dll:0x2a2d00: CDAC_Modifier method taking one bool (called with false when a modifier ends itself).
void FUN_2a2d00(CDAC_Modifier* pModifier, bool bFlag);

class CGameSceneNode;

// server.dll:0x759bd0: moves a scene node to *pvecOrigin (rcx = CBaseEntity::m_pGameSceneNode).
void FUN_759bd0(CGameSceneNode* pNode, const Vector* pvecOrigin);

// server.dll:0x2b65f0: deals flDamage from pAttacker to pVictim for pAbility (the three ints are passed as 4, 0, 0
// by CDAC_Modifier_DoomBringer_Doom; names unknown).
void FUN_2b65f0(CDAC_NPC* pAttacker, CDAC_NPC* pVictim, CDAC_Ability* pAbility, float flDamage, int nArg4, int nArg5, int nArg6);

// server.dll:0x2b1cd0: CDAC_NPC test (reads the unit's modifier manager, +0x440); returns bool, name unknown.
bool FUN_2b1cd0(CDAC_NPC* pUnit);
