#pragma once
// The one declaration of the heal function; it needs no particular entity lookup header.

#include "../../../include/source2/server_entities.h"

// server.dll:0x2b6880 (guess: function and parameter names). 0 when the unit is not alive (IsAlive, CBaseEntity slot 146), otherwise the
// new health minus the old one, which the regeneration of units (server.dll:0x2b1731) reports as gain.
// pInflictor is a CBaseEntity*: mac552 server 0x56dbf0 (str "Heal >10k! Unit %d, healer %d, ...") reads its entity identity for a handle and
// converts it with dynamic_cast<CDAC_Ability*> from CBaseEntity; lifesteal handlers pass the attacked unit, heal ticks pass the ability.
int DAC_HealUnit(CDAC_NPC* pUnit, float flAmount, CBaseEntity* pInflictor, bool bAllowOverheal, bool bIsRegen, CDAC_NPC* pHealer);
