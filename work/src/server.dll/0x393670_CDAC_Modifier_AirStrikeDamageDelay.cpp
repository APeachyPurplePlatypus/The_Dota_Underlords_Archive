// src: RTTI CDAC_Modifier_AirStrikeDamageDelay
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


class CDAC_Modifier_AirStrikeDamageDelay : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "damage"
    float m_844; // +0x844, str "fire_duration"
    int m_848; // +0x848, str "row"
    int m_84c; // +0x84c, str "col"
    int m_850; // +0x850, str "range"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_AirStrikeDamageDelay::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("damage", 0);
    m_844 = pKV->GetFloat("fire_duration", 0.0f);
    m_848 = pKV->GetInt("row", 0);
    m_84c = pKV->GetInt("col", 0);
    m_850 = pKV->GetInt("range", 0);
    m_flThinkInterval = 2.0f;
    m_flThinkTimeAccumulator = 0.0f;
}
