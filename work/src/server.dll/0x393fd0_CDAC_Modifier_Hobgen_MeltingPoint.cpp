// src: RTTI CDAC_Modifier_Hobgen_MeltingPoint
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


class CDAC_Modifier_Hobgen_MeltingPoint : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "armor_loss_per_second"
    int m_844; // +0x844, str "const"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Hobgen_MeltingPoint::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetFloat("armor_loss_per_second", 0.0f);
    m_844 = 0x0;
    m_flThinkInterval = 1.0f;
    m_flThinkTimeAccumulator = 0.0f;
}
