// src: RTTI and strings; server.dll:0x11dff0

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

// src: server.dll:0x29dda0, defined in work/src/server.dll/0x29dda0_DAC_ApplyPoison.cpp; guess: name
int DAC_ApplyPoison(CBaseEntity* pCaster, CDAC_NPC* pTarget, CDAC_Ability* pAbility);

class CDAC_Modifier_Venomancer_PoisonSting : public CDAC_Modifier {
public:
    CModifierFunctionResult PoisonTarget(const CModifierParams& params); // src: server.dll:0x11dff0; guess: name
};

// Every attack poisons its target.
CModifierFunctionResult CDAC_Modifier_Venomancer_PoisonSting::PoisonTarget(const CModifierParams& params) {
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) && pTarget && pAttacker &&
        EntityFromHandle(params.hattacker) == GetModifierParent(this) &&
        EntityFromHandle(params.hattacker)->m_iTeamNum != pTarget->m_iTeamNum &&
        !FUN_2b1cd0(pAttacker) && !HasModifierState(pTarget, MODIFIER_STATE_MAGIC_IMMUNE)) {
        // A summoned attacker does not poison a unit that has the three-star Beastmaster modifier.
        if (!DACGameRules()->m_pGameMode->AreThreeStarAbilitiesEnabled() || !EntityFromHandle(pAttacker->m_hSummonOwner) ||
            !pTarget->m_pModifierManager->FindModifierByName("modifier_beastmaster_3star", nullptr) || pAttacker->m_bSpecialSummon) {
            DAC_ApplyPoison(GetModifierParent(this), pTarget, GetModifierAbility(this));
        }
    }
    return 0.0f;
}
