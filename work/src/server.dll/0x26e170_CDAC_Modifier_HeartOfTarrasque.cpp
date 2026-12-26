// src: RTTI CDAC_Modifier_HeartOfTarrasque
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_HeartOfTarrasque : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "health_bonus"
    float m_844; // +0x844, str "bonus_hp_regen"
    int m_848; // +0x848, str "bonus_damage_multiplier"
    int m_84c; // +0x84c, str "bonus_damage_divisor"
    int m_850; // +0x850, str "death_health_bonus"
    int m_854; // +0x854, str "death_heath_aoe"
    int m_858; // +0x858, str "const"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_HeartOfTarrasque::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("health_bonus", 0);
    m_844 = pKV->GetFloat("bonus_hp_regen", 0.0f);
    m_848 = pKV->GetInt("bonus_damage_multiplier", 0);
    m_84c = pKV->GetInt("bonus_damage_divisor", 0);
    m_850 = pKV->GetInt("death_health_bonus", 0);
    m_854 = pKV->GetInt("death_heath_aoe", 0);
    m_858 = 0x0;
}
