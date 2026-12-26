// src: RTTI CDAC_Modifier_Skadi
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
    unsigned long long GetUint64(const char* pFieldName, unsigned long long nDefault);   // -> FUN_be0bd0
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Skadi : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "bonus_health"
    float m_844; // +0x844, str "cold_duration_melee"
    float m_848; // +0x848, str "cold_duration_ranged"
    int m_84c; // +0x84c, str "cold_movement_speed"
    int m_850; // +0x850, str "cold_attack_speed"
    int m_854; // +0x854, str "offensive_attack_speed_steal"
    int m_858; // +0x858, str "defensive_cold_attack_speed_bonus"
    int m_85c; // +0x85c, str "support_attacks_to_disarm"
    int m_860; // +0x860, str "support_disarm_duration"
    int m_864; // +0x864, str "const"
    int m_868; // +0x868, str "const"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Skadi::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("bonus_health", 0);
    m_844 = pKV->GetFloat("cold_duration_melee", 0.0f);
    m_848 = pKV->GetFloat("cold_duration_ranged", 0.0f);
    m_84c = pKV->GetInt("cold_movement_speed", 0);
    m_850 = pKV->GetInt("cold_attack_speed", 0);
    m_854 = pKV->GetInt("offensive_attack_speed_steal", 0);
    m_858 = pKV->GetInt("defensive_cold_attack_speed_bonus", 0);
    m_85c = pKV->GetInt("support_attacks_to_disarm", 0);
    m_860 = pKV->GetInt("support_disarm_duration", 0);
    m_864 = 0x0;
    m_868 = 0x0;
}
