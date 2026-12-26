// src: RTTI CDAC_Modifier_Anessix_HellInACell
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


class CDAC_Modifier_Anessix_HellInACell : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "stun_duration"
    int m_844; // +0x844, str "range"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Anessix_HellInACell::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetFloat("stun_duration", 0.0f);
    m_844 = pKV->GetInt("range", 0);
    m_flThinkInterval = 0.25f;
    m_flThinkTimeAccumulator = 0.0f;
}
