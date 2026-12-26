#pragma once
#include "server_dac_modifier_combat_ops.h"
#include "server_dac_particlemgr.h"

extern Vector g_vecInvalidPosition; // src: server.dll 0x1134bf0, server_abilities.h

// src: RTTI CDAC_Modifier_TemplarAssassin_RefractionAbsorb
class CDAC_Modifier_TemplarAssassin_RefractionAbsorb : public CDAC_Modifier {
public:
    int m_nDamageThreshold; // src: str "damage_threshold" in 0xd3570
    CModifierFunctionResult AbsorbDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_TemplarAssassin_RefractionAbsorb, m_nDamageThreshold) == 0x840, "damage threshold");

// src: server.dll 0x2a2d00, four-argument source signature per nc1 ruling.
void Server_DACModifierDestroy(CDAC_Modifier* pModifier, bool bImmediate, CDAC_NPC* pSource, CDAC_Ability* pAbility);
