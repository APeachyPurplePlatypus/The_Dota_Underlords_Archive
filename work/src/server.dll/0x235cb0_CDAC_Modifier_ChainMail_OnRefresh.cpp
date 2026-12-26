// src: RTTI CDAC_Modifier_ChainMail (vtable server.dll:0xd4d4a0; OnCreated slot 68 = 0x235a10, OnRefresh slot 69 = 0x235cb0)
// src: str "bonus_armor", "defensive_bonus_armor", "offensive_damage_return", "support_aoe_armor", "support_aoe_radius" (KeyValues keys)
// The class's modifier-function handlers are recorded from 0x236060_CDAC_Modifier_ChainMail.cpp and
// 0x235d70_CDAC_Modifier_ChainMail_FUN_235d70.cpp (same class declaration, extended here by the members OnCreated
// stores after m_nOffensiveDamageReturn).
#include "include/dac_modifier_events.h"
#include "../../include/source2/tier1/keyvalues.h"

class CDAC_Modifier_ChainMail : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV) override;

    int32_t m_nBonusArmor;            // +0x840 str "bonus_armor"
    int32_t m_nDefensiveBonusArmor;   // +0x844 str "defensive_bonus_armor"
    int32_t m_nOffensiveDamageReturn; // +0x848 str "offensive_damage_return"
    int32_t m_nSupportAoeArmor;       // +0x84c str "support_aoe_armor" (stored by OnCreated only)
    int32_t m_nSupportAoeRadius;      // +0x850 str "support_aoe_radius"
    CDAC_Modifier* m_pAuraModifier;   // +0x858 guess: name; the modifier OnCreated adds to the parent (0x235c8f)
};
static_assert(offsetof(CDAC_Modifier_ChainMail, m_pAuraModifier) == 0x858, "+0x858");

// server.dll:0x235cb0 (156 B)
void CDAC_Modifier_ChainMail::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nBonusArmor = pKV->GetInt("bonus_armor", 0);
    m_nDefensiveBonusArmor = pKV->GetInt("defensive_bonus_armor", 0);
    m_nOffensiveDamageReturn = pKV->GetInt("offensive_damage_return", 0);
    m_nSupportAoeRadius = pKV->GetInt("support_aoe_radius", 0);
    if (m_pAuraModifier)
        m_pAuraModifier->OnRefresh(pKV);
}
