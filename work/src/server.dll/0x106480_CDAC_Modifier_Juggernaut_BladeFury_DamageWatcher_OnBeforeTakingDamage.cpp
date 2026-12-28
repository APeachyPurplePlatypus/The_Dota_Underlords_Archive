// src: RTTI CDAC_Modifier_Juggernaut_BladeFury_DamageWatcher
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "source2/server_abilities.h"

// src: guess - 0x2bc160 asks the unit's modifiers for MODIFIER_PROPERTY_FORCE_ATTACK_TARGET and returns GetForceAttackTarget()
CDAC_NPC* FUN_2bc160(CDAC_NPC* pUnit);

class CDAC_Modifier_Juggernaut_BladeFury_DamageWatcher : public CDAC_Modifier {
public:
    CModifierFunctionResult OnBeforeTakingDamage(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_EVENT_ON_BEFORE_TAKING_DAMAGE
// server.dll:0x106480 (955 B): magical damage to the parent starts the blade fury when it can be cast
CModifierFunctionResult CDAC_Modifier_Juggernaut_BladeFury_DamageWatcher::OnBeforeTakingDamage(const CModifierParams& params)
{
    if (GetModifierParent(this) != ToDACNPC(EntityFromHandle(params.htarget)))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (params.nDamageType != DAMAGE_TYPE_MAGICAL)
        return 0.0f;
    if (!GetModifierParent(this)->IsAlive() || HasModifierState(GetModifierParent(this), MODIFIER_STATE_STUNNED))
        return 0.0f;
    if (FUN_2bc160(GetModifierParent(this)))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_SILENCED) || HasModifierState(GetModifierParent(this), MODIFIER_STATE_HEXED))
        return 0.0f;

    CDAC_Ability* pBladeFury = GetModifierAbility(this);
    if (pBladeFury && pBladeFury->m_iLevel > 0 && pBladeFury->IsAbilityActivatable() && DAC_Ability_CanCastCommon(pBladeFury))
        pBladeFury->ReleaseChanneledEffect();
    return 0.0f;
}
