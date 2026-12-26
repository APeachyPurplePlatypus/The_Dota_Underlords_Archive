// src: RTTI CDAC_Modifier_WildRumpus (bases CDAC_Modifier_Talent_Anessix, CDAC_Modifier_Talent, CDAC_Modifier;
//      vtable server.dll:0xdd37f8); str "keywordBuff", "attackSpeed" (OnCreated server.dll:0x34fc70)
// Modifier-function handlers of the class (registered by DeclareFunctions server.dll:0x350340, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_modifier_wild_rumpus.h"

// src: schema enum modifierfunction MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (+0x1b8); registered by FUN_350340
CModifierFunctionResult CDAC_Modifier_WildRumpus::GetModifierAttackSpeedBonus_Constant(const CModifierParams& params)
{
    if (!FUN_34fce0())
        return 0.0f;
    return (float)(GetStackCount() * m_nAttackSpeed);
}
