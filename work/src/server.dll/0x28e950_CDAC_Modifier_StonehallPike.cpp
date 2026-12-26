// src: RTTI CDAC_Modifier_StonehallPike
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_StonehallPike : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "damage_per_kill"
    int m_844; // +0x844, str "attack_damage"
    int m_848; // +0x848, str "max_damage"
    int m_84c; // +0x84c, str "offensive_damage_per_kill"
    int m_850; // +0x850, str "defensive_heal_each_kill"
    int m_854; // +0x854, str "support_kill_threshold"
    int m_858; // +0x858, str "support_bonus_aspd"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_StonehallPike::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("damage_per_kill", 0);
    m_848 = pKV->GetInt("max_damage", 0);
    m_844 = pKV->GetInt("attack_damage", 0);
    m_84c = pKV->GetInt("offensive_damage_per_kill", 0);
    m_850 = pKV->GetInt("defensive_heal_each_kill", 0);
    m_854 = pKV->GetInt("support_kill_threshold", 0);
    m_858 = pKV->GetInt("support_bonus_aspd", 0);
}
