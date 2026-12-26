// src: RTTI CDAC_Modifier_HealingAura
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState0[0x90 - 0];
    float m_flThinkInterval;          // +0x90
    float m_flThinkTimeAccumulator;   // +0x94
    char m_pBaseState1[0x840 - 0x98];
};


class CDAC_Modifier_HealingAura : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "health_regen"
    int m_844; // +0x844, str "defensive_health_regen"
    float m_848; // +0x848, str "offensive_aspd_multiplier"
    int m_84c; // +0x84c, str "heal_range"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_HealingAura::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("health_regen", 0);
    m_844 = pKV->GetInt("defensive_health_regen", 0);
    m_848 = pKV->GetFloat("offensive_aspd_multiplier", 0.0f);
    m_84c = pKV->GetInt("heal_range", 0);
    m_flThinkInterval = 1.0f;
    m_flThinkTimeAccumulator = 0.0f;
}
