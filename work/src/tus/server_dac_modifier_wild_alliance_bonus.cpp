// src: RTTI and strings; server.dll:0x311240, 0x311170 (OnCreated stores both members)

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/tier1/utlstring.h"

// Gives an extra modifier to the units summoned by the alliance.
class CDAC_Modifier_WildAlliance_Bonus : public CDAC_Modifier {
public:
    CModifierFunctionResult ApplyBonusToSummon(const CModifierParams& params); // src: server.dll:0x311240; guess: name

    KeyValues* m_pModifierData;  // +0x840 guess: name; copy of the creation keys, named after "modifier_name"
    CUtlString m_sModifierName;  // +0x848 "modifier_name"
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_Bonus, m_pModifierData) == 0x840, "CDAC_Modifier_WildAlliance_Bonus::m_pModifierData offset");
static_assert(offsetof(CDAC_Modifier_WildAlliance_Bonus, m_sModifierName) == 0x848, "CDAC_Modifier_WildAlliance_Bonus::m_sModifierName offset");

CModifierFunctionResult CDAC_Modifier_WildAlliance_Bonus::ApplyBonusToSummon(const CModifierParams& params) {
    CDAC_NPC* pSummon = ToDACNPC(EntityFromHandle(params.htarget));
    if (pSummon && pSummon->m_pModifierManager->FindModifierByName("modifier_wild_summon", nullptr) && m_sModifierName.Length() != 0) {
        pSummon->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), m_sModifierName.Get(), m_pModifierData, false);
    }
    return 0.0f;
}
