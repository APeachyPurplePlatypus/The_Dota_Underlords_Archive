// src: RTTI CDAC_Modifier_Aegis
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Aegis : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "resurrect_delay"
    int m_844; // +0x844, str "health_percent"
    int m_848; // +0x848, str "revenge_damage_percent"
    int m_84c; // +0x84c, str "fear_range"
    float m_850; // +0x850, str "fear_duration"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Aegis::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetFloat("resurrect_delay", 0.0f);
    m_844 = pKV->GetInt("health_percent", 0);
    m_848 = pKV->GetInt("revenge_damage_percent", 0);
    m_84c = pKV->GetInt("fear_range", 0);
    m_850 = pKV->GetFloat("fear_duration", 0.0f);
}
