// src: RTTI CDAC_Modifier_OrbOfVenom
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_OrbOfVenom : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "dps"
    float m_844; // +0x844, str "venom_duration"
    float m_848; // +0x848, str "support_multiplier"
    int m_84c; // +0x84c, str "defensive_wound"
    int m_850; // +0x850, str "defensive_aspdslow"
    int m_854; // +0x854, str "offensive_dps"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_OrbOfVenom::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("dps", 0);
    m_844 = pKV->GetFloat("venom_duration", 0.0f);
    m_848 = pKV->GetFloat("support_multiplier", 0.0f);
    m_84c = pKV->GetInt("defensive_wound", 0);
    m_850 = pKV->GetInt("defensive_aspdslow", 0);
    m_854 = pKV->GetInt("offensive_dps", 0);
}
