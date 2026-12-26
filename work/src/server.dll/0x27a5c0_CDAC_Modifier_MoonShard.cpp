// src: RTTI CDAC_Modifier_MoonShard
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_MoonShard : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "attack_speed"
    int m_844; // +0x844, str "offensive_attack_speed"
    int m_848; // +0x848, str "defensive_evade_frequency"
    int m_84c; // +0x84c, str "support_attack_speed"
    int m_850; // +0x850, str "support_attack_damage_reduction"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_MoonShard::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("attack_speed", 0);
    m_844 = pKV->GetInt("offensive_attack_speed", 0);
    m_848 = pKV->GetInt("defensive_evade_frequency", 0);
    m_84c = pKV->GetInt("support_attack_speed", 0);
    m_850 = pKV->GetInt("support_attack_damage_reduction", 0);
}
