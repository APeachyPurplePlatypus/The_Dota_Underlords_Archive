// src: RTTI CDAC_Modifier_Butterfly
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Butterfly : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "attack_damage"
    int m_844; // +0x844, str "attack_speed"
    int m_848; // +0x848, str "evasion"
    int m_84c; // +0x84c, str "offensive_attack_damage"
    int m_850; // +0x850, str "offensive_attack_speed"
    int m_854; // +0x854, str "defensive_evasion"
    int m_858; // +0x858, str "support_mana_gain_on_evade"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_Butterfly::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("attack_damage", 0);
    m_844 = pKV->GetInt("attack_speed", 0);
    m_848 = pKV->GetInt("evasion", 0);
    m_84c = pKV->GetInt("offensive_attack_damage", 0);
    m_850 = pKV->GetInt("offensive_attack_speed", 0);
    m_854 = pKV->GetInt("defensive_evasion", 0);
    m_858 = pKV->GetInt("support_mana_gain_on_evade", 0);
}
