// src: RTTI CDAC_Modifier_VitalityBooster
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_VitalityBooster : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "health_bonus"
    int m_844; // +0x844, str "defensive_health_bonus"
    int m_848; // +0x848, str "offensive_bonus_damage"
    int m_84c; // +0x84c, str "support_extra_lives"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_VitalityBooster::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("health_bonus", 0);
    m_848 = pKV->GetInt("offensive_bonus_damage", 0);
    m_844 = pKV->GetInt("defensive_health_bonus", 0);
    m_84c = pKV->GetInt("support_extra_lives", 0);
}
