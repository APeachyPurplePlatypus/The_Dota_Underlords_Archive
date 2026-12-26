// src: RTTI CDAC_Modifier_BlackKingBar_Immune (base CDAC_Modifier; vtable server.dll:0xd40a60);
//      str "offensive_attack_damage" (OnCreated FUN_22b200, OnRefresh FUN_22b230)
// CDAC_Ability::IsItem (slot 214) is the frozen server_entities.h declaration.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_BlackKingBar_Immune : public CDAC_Modifier {
public:
    int32_t m_nOffensiveAttackDamage;    // +0x840 str "offensive_attack_damage"
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_BlackKingBar_Immune, m_nOffensiveAttackDamage) == 0x840, "m_nOffensiveAttackDamage");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_22b260 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_BlackKingBar_Immune::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
// BODY-BEGIN
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_Ability* pAbility = GetModifierAbility(this);
    if (pAbility && pAbility->IsItem() && HasOffensiveGem())
        return m_nOffensiveAttackDamage;
    return 0.0f;
// BODY-END
}
