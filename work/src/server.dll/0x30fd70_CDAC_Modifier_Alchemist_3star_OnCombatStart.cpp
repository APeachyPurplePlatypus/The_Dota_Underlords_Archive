#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Alchemist_3star. DeclareFunctions at 0x14a750
// registers slots 93 and 94 at modifier-function table offsets 0x788 and 0x7a0.
class CDAC_Modifier_Alchemist_3star : public CDAC_Modifier {
public:
    virtual CModifierFunctionResult OnCombatStart(const CModifierParams& params);
    virtual CModifierFunctionResult OnUnitSummoned(const CModifierParams& params);
    virtual void ApplyChemicalRage(); // src: guess - slot 95 builds the chemical rage transformation at 0x30fe70
};

// src: schema MODIFIER_EVENT_ON_COMBAT_START (216)
CModifierFunctionResult CDAC_Modifier_Alchemist_3star::OnCombatStart(const CModifierParams& params)
{
    ApplyChemicalRage();
    return 0.0f;
}
