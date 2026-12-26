// src: RTTI CDAC_Modifier_Synergy_Knight_Buff (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdce878;
//      OnCreated slot 68 = 0x2f3ee0)
// src: str "physical_reduction", "magical_reduction" (OnCreated KeyValues keys)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Knight_Buff : public CDAC_Modifier_Synergy {
public:
    // server.dll:0x2f4150 (chained): tests the attacking unit against the knight buff (both handlers gate on it);
    // returns bool, name unknown.
    bool FUN_2f4150(CDAC_NPC* pAttacker);

    // src: schema enum modifierfunction MODIFIER_PROPERTY_MAGICAL_RESISTANCE_DIRECT_MODIFICATION; registered at +0x2c0
    //      by FUN_2f3ec0
    CModifierFunctionResult GetModifierMagicalResistanceDirectModification(const CModifierParams& params);
    // src: schema enum modifierfunction MODIFIER_PROPERTY_INCOMING_PHYSICAL_DAMAGE_PERCENTAGE; registered at +0x248
    //      by FUN_2f3ec0
    CModifierFunctionResult GetModifierIncomingPhysicalDamage_Percentage(const CModifierParams& params);

    int32_t m_nPhysicalReduction; // +0x850 str "physical_reduction"
    int32_t m_nMagicalReduction;  // +0x854 str "magical_reduction"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Knight_Buff, m_nMagicalReduction) == 0x854, "+0x854");

// server.dll:0x2f4360 (181 B)
CModifierFunctionResult CDAC_Modifier_Synergy_Knight_Buff::GetModifierMagicalResistanceDirectModification(const CModifierParams& params)
{
    if (!FUN_2f4150(ToDACNPC(EntityFromHandle(params.hattacker))))
        return 0.0f;
    return (float)m_nMagicalReduction;
}

// server.dll:0x2f4420 (188 B)
CModifierFunctionResult CDAC_Modifier_Synergy_Knight_Buff::GetModifierIncomingPhysicalDamage_Percentage(const CModifierParams& params)
{
    if (!FUN_2f4150(ToDACNPC(EntityFromHandle(params.hattacker))))
        return 0.0f;
    return (float)-m_nPhysicalReduction;
}
