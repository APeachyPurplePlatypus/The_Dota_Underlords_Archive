// src: RTTI CDAC_Modifier_HeaddressBuffAura
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_HeaddressBuffAura : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "health_regen"
    int m_844; // +0x844, str "defensive_health_regen"
    int m_848; // +0x848, str "support_aura_aoe"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_HeaddressBuffAura::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_848 = pKV->GetInt("support_aura_aoe", 0);
    m_844 = pKV->GetInt("defensive_health_regen", 0);
    m_840 = pKV->GetInt("health_regen", 0);
}
