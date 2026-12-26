// src: RTTI CDAC_Modifier_Enchantress_Untouchable_Slow (base CDAC_Modifier; vtable server.dll:0xdc3a40);
//      str "slow_attack_speed" (OnCreated FUN_30dbd0, OnRefresh FUN_30ddd0)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: FUN_2a2d00 (ends the modifier; signature as in work/src/server.dll/include/w189_dac_modifier_decls.h)
void FUN_2a2d00(CDAC_Modifier* pModifier, bool bFlag);

class CDAC_Modifier_Enchantress_Untouchable_Slow : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackRecordDestroy(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_RECORD_DESTROY (+0x7b0) and MODIFIER_EVENT_ON_ATTACK_FAIL
//      (+0x590); registered by FUN_30de00 (vtable slot 75); identical code folded with CDAC_Modifier_Primordial_Slow
//      (ON_ATTACK, ON_ATTACK_FAIL) and CDAC_Modifier_Kunkka_Tidebringer (ON_ATTACK_START, ON_ATTACK_RECORD_DESTROY,
//      ON_ATTACK_FAIL); the name follows the first registration
CModifierFunctionResult CDAC_Modifier_Enchantress_Untouchable_Slow::OnAttackRecordDestroy(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (pAttacker && pAttacker == GetModifierParent(this))
        FUN_2a2d00(this, false);
    return 0.0f;
}
