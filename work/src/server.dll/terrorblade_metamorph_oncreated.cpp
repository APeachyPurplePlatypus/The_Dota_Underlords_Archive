// src: RTTI CDAC_Modifier_Terrorblade_Metamorph, slot 68 (server.dll 0xe6f30).
#include "source2/dac_modifier.h"
#include "source2/tier1/keyvalues.h"

class CDAC_Modifier_Terrorblade_Metamorph : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;

    // src: guess - field names from the corresponding KeyValues strings.
    int m_iBonusAttackSpeed;
    int m_iBonusAttackDamage;
    int m_iBonusAttackRange;
    int m_iLevel;
};

void CDAC_Modifier_Terrorblade_Metamorph::OnCreated(KeyValues* pKV)
{
    m_iBonusAttackSpeed = pKV->GetInt("bonus_attack_speed");
    m_iBonusAttackDamage = pKV->GetInt("bonus_attack_damage");
    m_iBonusAttackRange = pKV->GetInt("bonus_attack_range");
    m_iLevel = pKV->GetInt("iLevel");
    SetSynergyLevel(m_iLevel);
}
