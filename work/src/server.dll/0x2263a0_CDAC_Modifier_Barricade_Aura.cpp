// src: RTTI CDAC_Modifier_Barricade_Aura (base CDAC_Modifier; vtable server.dll:0xd3f5d0);
//      str "range", "defensive_hp", "offensive_return" (OnCreated server.dll:0x226020)
// Modifier-function handlers of the class (registered by DeclareFunctions server.dll:0x226380, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Barricade_Aura : public CDAC_Modifier {
public:
    int32_t m_nRange;             // +0x840 str "range"
    int32_t m_nDefensiveHP;       // +0x844 str "defensive_hp"
    int32_t m_nOffensiveReturn;   // +0x848 str "offensive_return"
    CModifierFunctionResult FUN_2263a0(const CModifierParams& params);
    CModifierFunctionResult GetModifierHealthBonus(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Barricade_Aura, m_nOffensiveReturn) == 0x848, "m_nOffensiveReturn");

// Upgrade id passed to HasDefensiveGem(int) by both handlers (mov edx,0x27b7).
static const int BARRICADE_NEW_ITEM_ID = 10167;

// src: schema enum modifierfunction MODIFIER_PROPERTY_BYPASSES_HEALING_RESTRICTIONS (+0x830); registered by FUN_226380
CModifierFunctionResult CDAC_Modifier_Barricade_Aura::FUN_2263a0(const CModifierParams& params)
{
    if (HasDefensiveGem(BARRICADE_NEW_ITEM_ID))
        return 1.0f;
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_HEALTH_BONUS (+0x310); registered by FUN_226380
CModifierFunctionResult CDAC_Modifier_Barricade_Aura::GetModifierHealthBonus(const CModifierParams& params)
{
    if (HasDefensiveGem(BARRICADE_NEW_ITEM_ID))
        return (float)m_nDefensiveHP;
    return 0.0f;
}
