// src: RTTI CDAC_Modifier_Slark_DarkPact
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Slark_DarkPact : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "radius"
    int m_844; // +0x844, str "total_damage"
    int m_848; // +0x848, str "total_pulses"
    int m_84c; // +0x84c, str "self_harm_pct"
    float m_850; // +0x850, str "pulse_interval"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Slark_DarkPact::OnCreated(KeyValues* pKV)
{
    m_850 = pKV->GetFloat("pulse_interval", 0.0f);
    m_840 = pKV->GetInt("radius", 0);
    m_844 = pKV->GetInt("total_damage", 0);
    m_848 = pKV->GetInt("total_pulses", 0);
    m_84c = pKV->GetInt("self_harm_pct", 0);
}
