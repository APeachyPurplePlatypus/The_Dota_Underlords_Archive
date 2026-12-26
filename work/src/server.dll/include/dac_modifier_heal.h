#pragma once
// src: guess - server.dll:0x2b6880 (CDAC_NPC heal helper called by CDAC_Modifier interval hooks such as
//      CDAC_Modifier_AnessixMartyrsBoon::OnIntervalThink 0x35d6e0 and CDAC_Modifier_Druid_Death_Heal_Over_Time 0x2465d0).

#include "w189_dac_modifier_calls.h"

// src: guess - server.dll:0x2b6880: heals pUnit by flAmount for pInflictor/pHealer (starts with pUnit->IsAlive() at slot 146).
void DAC_HealUnit(CDAC_NPC* pUnit, float flAmount, CBaseEntity* pInflictor, bool bAllowOverheal, bool bIsRegen, CDAC_NPC* pHealer);
