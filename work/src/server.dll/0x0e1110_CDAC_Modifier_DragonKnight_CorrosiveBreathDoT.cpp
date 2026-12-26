// src: RTTI CDAC_Modifier_DragonKnight_CorrosiveBreathDoT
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


class CDAC_Modifier_DragonKnight_CorrosiveBreathDoT : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "corrosive_breath_damage"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_DragonKnight_CorrosiveBreathDoT::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("corrosive_breath_damage", 0);
    m_flThinkInterval = 1.0f;
    m_flThinkTimeAccumulator = 0.0f;
}
