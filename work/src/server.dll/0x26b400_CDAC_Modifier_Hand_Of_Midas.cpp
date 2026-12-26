// src: RTTI CDAC_Modifier_Hand_Of_Midas
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Hand_Of_Midas : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "attack_speed"
    int m_844; // +0x844, str "gold"
    int m_848; // +0x848, str "percent_gold"
    int m_84c; // +0x84c, str "support_summon_percent_gold"
    int m_850; // +0x850, str "offensive_target_health_percent"
    int m_854; // +0x854, str "offensive_percent_crit"
    int m_858; // +0x858, str "defensive_heal_amount"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Hand_Of_Midas::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("attack_speed", 0);
    m_844 = pKV->GetInt("gold", 0);
    m_848 = pKV->GetInt("percent_gold", 0);
    m_84c = pKV->GetInt("support_summon_percent_gold", 0);
    m_850 = pKV->GetInt("offensive_target_health_percent", 0);
    m_854 = pKV->GetInt("offensive_percent_crit", 0);
    m_858 = pKV->GetInt("defensive_heal_amount", 0);
}
