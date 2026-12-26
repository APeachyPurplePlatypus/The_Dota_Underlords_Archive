#pragma once
// The spoken reaction of a unit to its own ability. src: server.dll:0x392470, 0x381470
#include "../../../include/source2/server_abilities.h"

// src: 0x13a4c0_CDAC_Modifier_FacelessVoid_TimeWalk_Tracker_OnTakeDamage.cpp (same inline helper)
inline const char* GetAbilityName(const CDAC_Ability* pAbility)
{
    const char* pszName = nullptr;
    if (pAbility->m_pAbilityData) {
        pszName = pAbility->m_pAbilityData->m_pszAbilityName;
        if (!pszName)
            pszName = "";
    }
    return pszName ? pszName : "<NoAbilityName>";
}

class CDACUnitSpeech; // guess: name; the object at server.dll:0x11f00c8 that 0x332ed0 works on
extern CDACUnitSpeech g_UnitSpeech;
// src: server.dll:0x332ed0 builds a criteria set that starts with "Concept". guess: parameter names; every use here passes 0 as the third
void FUN_332ed0(CDACUnitSpeech* pSpeech, CDAC_NPC* pUnit, CDAC_NPC* pOther, const char* pszAbilityName);
