// src: RTTI CDAC_Modifier_HeavensHalberd
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x26ed80, vtable slot 75).
#include "include/dac_modifier_events.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_abilities.h"

class CDAC_Modifier_HeavensHalberd : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params);
};

// The same cast tail as CDAC_Ability_Windrunner_Powershot::OnChannelFinish (server.dll:0x122e70). guess: name
inline void CastAbilityIfReady(CDAC_Ability* pAbility)
{
    if (static_cast<int32_t>(static_cast<uint32_t>(pAbility->m_iLevel) - 1u) < 0)
        return;
    if (!pAbility->IsAbilityActivatable())
        return;
    if (!DAC_Ability_CanCastCommon(pAbility))
        return;
    if (pAbility->GetMaxCharges() != 0 && pAbility->GetCurrentCharges() == 0)
        return;
    if (!pAbility->CheckCastCondition())
        return;
    if (pAbility->GetMaxCharges() > 0)
        pAbility->ConsumeCharge();
    pAbility->ReleaseChanneledEffect();
}

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED (+0x568); registered by server.dll:0x26ed80
// server.dll:0x26efe0 (784 B): a landed attack of the wearer casts the item on the target
CModifierFunctionResult CDAC_Modifier_HeavensHalberd::OnAttackLanded(const CModifierParams& params)
{
    if (ToDACNPC(EntityFromHandle(params.hattacker)) != GetModifierParent(this))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget)
        return 0.0f;
    if (HasModifierState(pTarget, MODIFIER_STATE_MAGIC_IMMUNE) || pTarget->m_bIsPlaceableItem)
        return 0.0f;
    CDAC_Ability* pAbility = GetModifierAbility(this);
    if (pAbility && pAbility->IsAbilityActivatable()) {
        SetHandlePartsFromEntity(reinterpret_cast<CEntityHandle&>(pAbility->m_hCastTarget), pTarget);
        CastAbilityIfReady(pAbility);
    }
    return 0.0f;
}
