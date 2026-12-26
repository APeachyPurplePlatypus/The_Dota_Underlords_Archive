// src: RTTI CDAC_Modifier_Primordial_Malefice_Killer
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Primordial_Malefice_Killer : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "damage"
    float m_844; // +0x844, str "malefice_duration"
    float m_848; // +0x848, str "tick_rate"
    float m_84c; // +0x84c, str "stun_duration"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Primordial_Malefice_Killer::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("damage", 0);
    m_844 = pKV->GetFloat("malefice_duration", 0.0f);
    m_848 = pKV->GetFloat("tick_rate", 0.0f);
    m_84c = pKV->GetFloat("stun_duration", 0.0f);
}
