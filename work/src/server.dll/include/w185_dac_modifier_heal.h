#pragma once
// src: call sites of server.dll:0x2b6880 (47 callers, CDAC_Modifier interval hooks such as
//      CDAC_Modifier_Druid_Death_Heal_Over_Time 0x2465d0), next to the w174/w189 lookups and callees.
// Name unknown, so it is declared as FUN_<rva> with the argument types the call sites show.

#include "w189_dac_modifier_calls.h"

// server.dll:0x2b6880: heals pUnit by flAmount for pAbility. It starts with pUnit->IsAlive() (CBaseEntity slot 146),
// keeps bArg4 (r9b, a bool), and takes the healing unit last. Passed as (false, true, caster) by the Druid heal tick.
// Third parameter is a CBaseEntity* (guess: name pInflictor): mac552 server 0x56dbf0 (str "Heal >10k! Unit %d, healer %d, ...")
// reads its entity identity for a handle and converts it with dynamic_cast<CDAC_Ability*> from CBaseEntity (helper
// 0x350310); lifesteal handlers pass the attacked unit, heal ticks pass the ability.
void FUN_2b6880(CDAC_NPC* pUnit, float flAmount, CBaseEntity* pInflictor, bool bArg4, bool bArg5, CDAC_NPC* pHealer);
