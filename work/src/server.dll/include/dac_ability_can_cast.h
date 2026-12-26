#pragma once
// Whether an ability can be cast now: the test a DAC unit repeats before and during a cast.
// src: server.dll:0x2c6290, 0x2c6550 (expanded inline). guess: name
#include "source2/server_abilities.h"

// src: server.dll:0xca000 (key "animationlength" of the ability definition, scaled by MODIFIER_PROPERTY_CASTTIME_PERCENTAGE). guess: name
float GetEffectiveAnimationLength(CDAC_Ability* pAbility);

inline bool CanCastNow(CDAC_Ability* pAbility)
{
    // Shipped code tests the sign of level - 1 (`cmp level, 1; js`), as in server.dll:0x26efe0: the subtraction is unsigned.
    const bool bTrained = static_cast<int32_t>(static_cast<uint32_t>(pAbility->m_iLevel) - 1u) >= 0;
    if (!bTrained || !pAbility->IsAbilityActivatable() || !DAC_Ability_CanCastCommon(pAbility))
        return false;
    if (pAbility->GetMaxCharges() != 0 && pAbility->GetCurrentCharges() == 0)
        return false;
    return pAbility->CheckCastCondition();
}
