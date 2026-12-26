// src: RTTI CDAC_Modifier_RaiseZombiesBuff (base CDAC_Modifier; vtable server.dll:0xda1328);
//      str "offensive_damage", "defensive_hp" (OnCreated server.dll:0x293990)
// Modifier-function handlers of the class (registered by DeclareFunctions server.dll:0x2939e0, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_RaiseZombiesBuff : public CDAC_Modifier {
public:
    int32_t m_nOffensiveDamage;   // +0x840 str "offensive_damage"
    int32_t m_nDefensiveHP;       // +0x844 str "defensive_hp"
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
    CModifierFunctionResult GetModifierHealthBonus(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_RaiseZombiesBuff, m_nDefensiveHP) == 0x844, "m_nDefensiveHP");

// Upgrade id passed to HasOffensiveGem(int) / HasDefensiveGem(int) (mov edx,0x27b8).
static const int TOMBSTONE_NEW_ITEM_ID = 10168;

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_2939e0
CModifierFunctionResult CDAC_Modifier_RaiseZombiesBuff::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    if (HasModifierState(LookupModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasOffensiveGem(TOMBSTONE_NEW_ITEM_ID))
        return (float)m_nOffensiveDamage;
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_HEALTH_BONUS (+0x310); registered by FUN_2939e0
CModifierFunctionResult CDAC_Modifier_RaiseZombiesBuff::GetModifierHealthBonus(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)
        || !HasDefensiveGem(TOMBSTONE_NEW_ITEM_ID))
        return 0.0f;
    return (float)(GetModifierParent(this)->GetMaxHealth() * m_nDefensiveHP) * 0.01f;
}
