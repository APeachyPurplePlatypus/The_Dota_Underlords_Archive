// src: RTTI (.?AVCDAC_Modifier_AnessixMartyrsBoon@@ in server.dll:0x35d840, 387 B)
//      str "end_of_medicine_talent", "instant_regret_talent", "sweet_talk_talent"
//      server.dll:0x2bfec0 (FUN_2bfec0 FindTalentByName)
//      schema enum modifierfunction: MODIFIER_PROPERTY_BASEDAMAGEOUTGOING_PERCENTAGE (45, +0x230),
//      MODIFIER_EVENT_ON_DEATH (167, +0x600), MODIFIER_PROPERTY_HYPE_GENERATION_PERCENTAGE (143, +0x540).

#include "include/dac_modifier_events.h"

class CDAC_Modifier_AnessixMartyrsBoon : public CDAC_Modifier {
public:
    virtual void DeclareFunctions(); // src: server.dll:0x35d840 (slot 75)

    CModifierFunctionResult GetModifierBaseDamageOutgoing_Percentage(const CModifierParams& params);
    CModifierFunctionResult OnDeath(const CModifierParams& params);
    CModifierFunctionResult GetModifierHypeGeneration_Percentage(const CModifierParams& params);

    uint8_t m_Opaque840[0x14]; // +0x840..+0x854 // RULE-EXCEPTION: filler-member, opaque modifier state before +0x854
    bool m_bEndOfMedicineFlag; // +0x854 (guess name)
};
static_assert(offsetof(CDAC_Modifier_AnessixMartyrsBoon, m_bEndOfMedicineFlag) == 0x854, "m_bEndOfMedicineFlag");

// server.dll:0x35d840 (387 B)
void CDAC_Modifier_AnessixMartyrsBoon::DeclareFunctions() {
    if (FUN_2bfec0(GetModifierCaster(this), "end_of_medicine_talent")) {
        m_bEndOfMedicineFlag = false;
        m_ModifierFunctions[MODIFIER_PROPERTY_BASEDAMAGEOUTGOING_PERCENTAGE] =
            static_cast<CModifierFunctionResult (CDAC_Modifier::*)(const CModifierParams&)>(
                &CDAC_Modifier_AnessixMartyrsBoon::GetModifierBaseDamageOutgoing_Percentage);
    }
    if (FUN_2bfec0(GetModifierCaster(this), "instant_regret_talent")) {
        m_ModifierFunctions[MODIFIER_EVENT_ON_DEATH] =
            static_cast<CModifierFunctionResult (CDAC_Modifier::*)(const CModifierParams&)>(
                &CDAC_Modifier_AnessixMartyrsBoon::OnDeath);
    }
    if (FUN_2bfec0(GetModifierCaster(this), "sweet_talk_talent")) {
        m_ModifierFunctions[MODIFIER_PROPERTY_HYPE_GENERATION_PERCENTAGE] =
            static_cast<CModifierFunctionResult (CDAC_Modifier::*)(const CModifierParams&)>(
                &CDAC_Modifier_AnessixMartyrsBoon::GetModifierHypeGeneration_Percentage);
    }
}
