// src: RTTI CDAC_Modifier_CorrosiveRain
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


class CDAC_Modifier_CorrosiveRain : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "tick_rate"
    float m_844; // +0x844, str "armor_loss"
    int m_848; // +0x848, str "const"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_CorrosiveRain::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetFloat("tick_rate", 0.0f);
    m_844 = pKV->GetFloat("armor_loss", 0.0f);
    m_848 = 0x0;
    m_flThinkInterval = m_840;
    m_flThinkTimeAccumulator = 0.0f;
}
