// src: RTTI CDAC_Modifier_Pudge_3star
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Pudge_3star : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "bonus_health_per_death"
    int m_844; // +0x844, str "magical_resistance"
    int m_848; // +0x848, str "radius"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Pudge_3star::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("bonus_health_per_death", 0);
    m_848 = pKV->GetInt("radius", 0);
    m_844 = pKV->GetInt("magical_resistance", 0);
}
