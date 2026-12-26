// src: RTTI CDAC_Modifier_CraniumBasher
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_CraniumBasher : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "bash_chance"
    float m_844; // +0x844, str "bash_duration"
    int m_848; // +0x848, str "bonus_chance_damage"
    int m_84c; // +0x84c, str "bonus_damage"
    int m_850; // +0x850, str "offensive_damage"
    int m_854; // +0x854, str "defensive_damage_reduction"
    float m_858; // +0x858, str "defensive_duration"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_CraniumBasher::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("bash_chance", 0);
    m_844 = pKV->GetFloat("bash_duration", 0.0f);
    m_848 = pKV->GetInt("bonus_chance_damage", 0);
    m_84c = pKV->GetInt("bonus_damage", 0);
    m_850 = pKV->GetInt("offensive_damage", 0);
    m_854 = pKV->GetInt("defensive_damage_reduction", 0);
    m_858 = pKV->GetFloat("defensive_duration", 0.0f);
}
