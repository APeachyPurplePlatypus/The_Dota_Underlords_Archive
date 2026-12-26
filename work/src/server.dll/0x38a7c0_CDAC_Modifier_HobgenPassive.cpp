// src: RTTI CDAC_Modifier_HobgenPassive (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*));
//      str "tick_amount", "hype_per_unit_burning", "power_increment".
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

// ---- CDAC_Modifier_HobgenPassive (server.dll:0x38a7c0, 207 B) ----
class CDAC_Modifier_HobgenPassive : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220)

    float m_flTickAmount;         // +0x840 ("tick_amount")
    float m_flHypePerUnitBurning; // +0x844 ("hype_per_unit_burning")
};
static_assert(offsetof(CDAC_Modifier_HobgenPassive, m_flHypePerUnitBurning) == 0x844, "m_flHypePerUnitBurning");

void CDAC_Modifier_HobgenPassive::OnCreated(KeyValues* pKV)
{
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    m_flTickAmount = pKV->GetFloat("tick_amount", 0.0f);
    m_flHypePerUnitBurning = pKV->GetFloat("hype_per_unit_burning", 0.0f);
    CDAC_NPC* pParent = GetModifierParent(this);
    // schema CDAC_NPC::m_fUnderPowerModifierIncrement is a float (type id 0xf...0a, as m_flTimeOfDeath);
    // the shared server_entities.h declares it uint32_t.
    reinterpret_cast<float&>(pParent->m_fUnderPowerModifierIncrement) = pKV->GetFloat("power_increment", 0.0f);
}
