// src: RTTI CDAC_Modifier_Synergy_Goblin (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdca768, 97 slots:
//      the class adds four virtual modifier-function handlers after the 93 CDAC_Modifier slots)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"

// Only the handlers are declared here: the class's data members (+0x850..+0x8b8) are not used by this file.
class CDAC_Modifier_Synergy_Goblin : public CDAC_Modifier_Synergy {
public:
    // src: registration FUN_2f3de0 (vtable slot 75) stores the virtual-call thunks of slots 93..96 into the
    //      modifierfunction table at +0x2a0, +0x2f8, +0x600, +0x7a0 (schema enum modifierfunction 59, 70, 167, 219).
    //      Names follow the schema enum values.
    virtual CModifierFunctionResult GetModifierPhysicalArmorBonus(const CModifierParams& params);   // slot 93, 0x3350b0
    virtual CModifierFunctionResult GetModifierConstantHealthRegen(const CModifierParams& params);  // slot 94, 0x3351b0
    virtual CModifierFunctionResult OnDeath(const CModifierParams& params);                         // slot 95, 0x335670
    virtual CModifierFunctionResult OnUnitSummoned(const CModifierParams& params);                  // slot 96, 0x335670
    void FUN_3356e0(); // src: FUN_3356e0 (486 B; called when a unit dies and when a unit is summoned)
};

// src: schema enum modifierfunction MODIFIER_EVENT_ON_DEATH (+0x600), vtable slot 95
CModifierFunctionResult CDAC_Modifier_Synergy_Goblin::OnDeath(const CModifierParams& params)
{
    FUN_3356e0();
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_EVENT_ON_UNIT_SUMMONED (+0x7a0), vtable slot 96. Same body as OnDeath;
//      the linker folded the two, so both slots hold server.dll:0x335670.
CModifierFunctionResult CDAC_Modifier_Synergy_Goblin::OnUnitSummoned(const CModifierParams& params)
{
    FUN_3356e0();
    return 0.0f;
}
