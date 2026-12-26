#pragma once
// src: RTTI CDAC_Ability_Beastmaster_WildAxes; Spawn 0x12b270 loads "axe_damage" into +0x538.
#include "source2/server_entities.h"
#include "source2/tier1/utlvector.h"
class CDAC_Ability_Beastmaster_WildAxes : public CDAC_Ability {
public:
    // src: guess - armor-adjusted estimate for both axes when the query category is one.
    int EstimateTwoAxeDamage(CDAC_NPC* target, int queryFlags, int category);
    CUtlVector<int> m_AxeDamage;
};
static_assert(offsetof(CDAC_Ability_Beastmaster_WildAxes, m_AxeDamage) == 0x538, "axe damage prefix");
// src: guess - prioritized modifier query determining whether extra armor applies; server.dll:0x2b1cd0.
bool FUN_2b1cd0(CDAC_NPC* target);
// src: guess - modifier-supplied additional armor; server.dll:0x2b2670.
float FUN_2b2670(CDAC_NPC* target);
