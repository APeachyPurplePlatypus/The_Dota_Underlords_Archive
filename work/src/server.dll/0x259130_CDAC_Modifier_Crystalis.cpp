// src: RTTI CDAC_Modifier_Crystalis
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Crystalis : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "attack_damage"
    int m_844; // +0x844, str "bonus_damage_chance"
    int m_848; // +0x848, str "bonus_damage_multiplier"
    int m_84c; // +0x84c, str "offensive_bonus_damage_multiplier"
    int m_850; // +0x850, str "support_bonus_damage"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_Crystalis::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("attack_damage", 0);
    m_844 = pKV->GetInt("bonus_damage_chance", 0);
    m_848 = pKV->GetInt("bonus_damage_multiplier", 0);
    m_84c = pKV->GetInt("offensive_bonus_damage_multiplier", 0);
    m_850 = pKV->GetInt("support_bonus_damage", 0);
}
