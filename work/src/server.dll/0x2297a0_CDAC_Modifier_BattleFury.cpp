// src: RTTI CDAC_Modifier_BattleFury (vtable server.dll:0xd40770; OnCreated slot 68 = 0x229630)
// src: str "cleave_damage_pct", "attack_damage", "offensive_attack_damage" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_BattleFury : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE; registered at +0xc8 by FUN_229770
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);

    int32_t m_nCleaveDamagePct;       // +0x840 str "cleave_damage_pct"
    int32_t m_nAttackDamage;          // +0x844 str "attack_damage"
    int32_t m_nOffensiveAttackDamage; // +0x848 str "offensive_attack_damage"
};
static_assert(offsetof(CDAC_Modifier_BattleFury, m_nOffensiveAttackDamage) == 0x848, "+0x848");

// server.dll:0x2297a0 (214 B)
CModifierFunctionResult CDAC_Modifier_BattleFury::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasOffensiveGem())
        return (float)m_nOffensiveAttackDamage;
    return (float)m_nAttackDamage;
}
