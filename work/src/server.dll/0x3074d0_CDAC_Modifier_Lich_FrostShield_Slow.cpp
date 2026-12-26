// src: RTTI CDAC_Modifier_Lich_FrostShield_Slow
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
    unsigned long long GetUint64(const char* pFieldName, unsigned long long nDefault);   // -> FUN_be0bd0
};

class CDAC_Modifier {
public:
    char m_pBaseState0[0x90 - 0];
    float m_flThinkInterval;          // +0x90
    float m_flThinkTimeAccumulator;   // +0x94
    char m_pBaseState1[0x840 - 0x98];
};


class CDAC_Modifier_Lich_FrostShield_Slow : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "tick_interval"
    int m_844; // +0x844, str "move_slow_pct"
    int m_848; // +0x848, str "attack_slow"
    int m_84c; // +0x84c, str "damage_per_second"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Lich_FrostShield_Slow::OnCreated(KeyValues* pKV)
{
    m_844 = pKV->GetInt("move_slow_pct", 0);
    m_848 = pKV->GetInt("attack_slow", 0);
    m_84c = pKV->GetInt("damage_per_second", 0);
    m_flThinkInterval = m_840 = pKV->GetFloat("tick_interval", 0.0f);
    m_flThinkTimeAccumulator = 0.0f;
}
