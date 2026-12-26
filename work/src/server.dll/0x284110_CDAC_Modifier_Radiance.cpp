// src: RTTI CDAC_Modifier_Radiance
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Radiance : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "attack_damage_over_time"
    int m_844; // +0x844, str "attack_damage_aoe"
    int m_848; // +0x848, str "offensive_bonus_damage"
    int m_84c; // +0x84c, str "defensive_miss_percent"
    int m_850; // +0x850, str "support_heal_over_time"
    int m_854; // +0x854, str "miss_percent"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Radiance::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("attack_damage_over_time", 0);
    m_844 = pKV->GetInt("attack_damage_aoe", 0);
    m_848 = pKV->GetInt("offensive_bonus_damage", 0);
    m_84c = pKV->GetInt("defensive_miss_percent", 0);
    m_850 = pKV->GetInt("support_heal_over_time", 0);
    m_854 = pKV->GetInt("miss_percent", 0);
}
