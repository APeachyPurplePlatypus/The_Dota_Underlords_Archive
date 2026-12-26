// src: RTTI CDAC_Modifier_Anessix_Passive (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*));
//      str "tick_amount", "hype_per_demon", "power_increment".
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w174_dac_entity_lookup.h"

// ---- CDAC_Modifier_Anessix_Passive (server.dll:0x355fb0, 193 B) ----
class CDAC_Modifier_Anessix_Passive : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220)

    float m_flTickAmount;   // +0x840 ("tick_amount")
    float m_flHypePerDemon; // +0x844 ("hype_per_demon")
};
static_assert(offsetof(CDAC_Modifier_Anessix_Passive, m_flHypePerDemon) == 0x844, "m_flHypePerDemon");

void CDAC_Modifier_Anessix_Passive::OnCreated(KeyValues* pKV)
{
    m_flTickAmount = pKV->GetFloat("tick_amount", 0.0f);
    m_flHypePerDemon = pKV->GetFloat("hype_per_demon", 0.0f);
    CDAC_NPC* pParent = GetModifierParent(this);
    // schema CDAC_NPC::m_fUnderPowerModifierIncrement is a float (type id 0xf...0a, as m_flTimeOfDeath);
    // the shared server_entities.h declares it uint32_t.
    reinterpret_cast<float&>(pParent->m_fUnderPowerModifierIncrement) = pKV->GetFloat("power_increment", 0.0f);
}
