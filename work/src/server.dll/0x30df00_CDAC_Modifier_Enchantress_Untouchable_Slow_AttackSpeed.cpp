// src: RTTI CDAC_Modifier_Enchantress_Untouchable_Slow (base CDAC_Modifier; vtable server.dll:0xdc3a40);
//      str "slow_attack_speed" (OnCreated server.dll:0x30dbd0, OnRefresh server.dll:0x30ddd0)
// Same class as work/src/server.dll/0x30de30_CDAC_Modifier_Enchantress_Untouchable_Slow_OnAttackRecordDestroy.cpp.
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Enchantress_Untouchable_Slow : public CDAC_Modifier {
public:
    int32_t m_nSlowAttackSpeed;   // +0x840 str "slow_attack_speed"
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Enchantress_Untouchable_Slow, m_nSlowAttackSpeed) == 0x840, "m_nSlowAttackSpeed");

// src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (+0x1b8); registered by FUN_30de00
CModifierFunctionResult CDAC_Modifier_Enchantress_Untouchable_Slow::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    CDAC_NPC* pCaster = GetModifierCaster(this);
    if (pCaster == pParent->GetCurrentEnemy()) {
        CDAC_NPC* pSource = GetModifierCaster(this);
        if (pSource && !HasModifierState(pSource, MODIFIER_STATE_PASSIVES_DISABLED))
            return (float)-m_nSlowAttackSpeed;
    }
    return 0.0f;
}
