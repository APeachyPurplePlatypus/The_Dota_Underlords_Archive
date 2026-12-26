// src: RTTI CDAC_Modifier_MaskOfDeath
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_MaskOfDeath : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "lifesteal_percentage"
    int m_844; // +0x844, str "defensive_spell_lifesteal_percentage"
    int m_848; // +0x848, str "support_extra_lifesteal_per_attack"
    float m_84c; // +0x84c, str "offensive_aspd_per_missing_health"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_MaskOfDeath::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("lifesteal_percentage", 0);
    m_844 = pKV->GetInt("defensive_spell_lifesteal_percentage", 0);
    m_84c = pKV->GetFloat("offensive_aspd_per_missing_health", 0.0f);
    m_848 = pKV->GetInt("support_extra_lifesteal_per_attack", 0);
}
