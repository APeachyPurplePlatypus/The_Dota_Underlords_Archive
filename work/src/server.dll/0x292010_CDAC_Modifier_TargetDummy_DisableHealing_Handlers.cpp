// src: RTTI CDAC_Modifier_TargetDummy_DisableHealing (base CDAC_Modifier; vtable server.dll:0xda0d40);
//      str "defensive_hp", "offensive_explosion" (OnCreated server.dll:0x291a50)
// Modifier-function handlers of the class (registered by DeclareFunctions server.dll:0x291ac0, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_modifier_targetdummy_healing.h"

// Upgrade id passed to HasDefensiveGem(int) by both handlers (mov edx,0x27b9).
static const int TARGET_DUMMY_NEW_ITEM_ID = 10169;

// src: schema enum modifierfunction MODIFIER_PROPERTY_BYPASSES_HEALING_RESTRICTIONS (+0x830); registered by FUN_291ac0
CModifierFunctionResult CDAC_Modifier_TargetDummy_DisableHealing::FUN_292010(const CModifierParams& params)
{
    if (HasDefensiveGem(TARGET_DUMMY_NEW_ITEM_ID))
        return 1.0f;
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_HEALTH_BONUS (+0x310); registered by FUN_291ac0
CModifierFunctionResult CDAC_Modifier_TargetDummy_DisableHealing::GetModifierHealthBonus(const CModifierParams& params)
{
    if (HasDefensiveGem(TARGET_DUMMY_NEW_ITEM_ID))
        return (float)m_nDefensiveHP;
    return 0.0f;
}
