// src: RTTI CDAC_Modifier_Alchemist_3star
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Alchemist_3star : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "attack_speed"
    float m_844; // +0x844, str "rage_duration"
    float m_848; // +0x848, str "transform_time"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Alchemist_3star::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("attack_speed", 0);
    m_844 = pKV->GetFloat("rage_duration", 0.0f);
    m_848 = pKV->GetFloat("transform_time", 0.0f);
}
