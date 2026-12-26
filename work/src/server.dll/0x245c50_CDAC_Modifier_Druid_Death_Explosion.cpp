// src: RTTI CDAC_Modifier_Druid_Death_Explosion
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Druid_Death_Explosion : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "heal_pct_per_second"
    float m_844; // +0x844, str "heal_duration"
    int m_848; // +0x848, str "range_in_cells"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Druid_Death_Explosion::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetFloat("heal_pct_per_second", 0.0f);
    m_844 = pKV->GetFloat("heal_duration", 0.0f);
    m_848 = pKV->GetInt("range_in_cells", 0);
}
