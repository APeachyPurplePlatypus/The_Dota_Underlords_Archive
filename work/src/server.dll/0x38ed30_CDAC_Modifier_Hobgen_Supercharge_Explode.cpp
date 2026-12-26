// src: RTTI CDAC_Modifier_Hobgen_Supercharge_Explode
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Hobgen_Supercharge_Explode : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "explode_damage_pct"
    float m_844; // +0x844, str "fire_duration"
    int m_848; // +0x848, str "range"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Hobgen_Supercharge_Explode::OnCreated(KeyValues* pKV)
{
    m_848 = pKV->GetInt("range", 0);
    m_840 = pKV->GetInt("explode_damage_pct", 0);
    m_844 = pKV->GetFloat("fire_duration", 0.0f);
}
