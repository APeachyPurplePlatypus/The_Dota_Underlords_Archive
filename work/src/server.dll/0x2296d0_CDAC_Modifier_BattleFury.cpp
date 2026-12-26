// src: RTTI CDAC_Modifier_BattleFury
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_BattleFury : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "cleave_damage_pct"
    int m_844; // +0x844, str "attack_damage"
    int m_848; // +0x848, str "offensive_attack_damage"
    int m_84c; // +0x84c, str "defensive_health_regen"
    int m_850; // +0x850, str "support_bonus_radius"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_BattleFury::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_844 = pKV->GetInt("attack_damage", 0);
    m_840 = pKV->GetInt("cleave_damage_pct", 0);
    m_848 = pKV->GetInt("offensive_attack_damage", 0);
    m_84c = pKV->GetInt("defensive_health_regen", 0);
    m_850 = pKV->GetInt("support_bonus_radius", 0);
}
