// src: RTTI CDAC_Modifier_GlovesOfHaste
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_GlovesOfHaste : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "attack_speed"
    int m_844; // +0x844, str "offensive_aspd"
    int m_848; // +0x848, str "support_mana_percent"
    int m_84c; // +0x84c, str "defensive_ministun_attacks"
    float m_850; // +0x850, str "defensive_ministun_duration"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_GlovesOfHaste::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("attack_speed", 0);
    m_844 = pKV->GetInt("offensive_aspd", 0);
    m_848 = pKV->GetInt("support_mana_percent", 0);
    m_84c = pKV->GetInt("defensive_ministun_attacks", 0);
    m_850 = pKV->GetFloat("defensive_ministun_duration", 0.0f);
}
