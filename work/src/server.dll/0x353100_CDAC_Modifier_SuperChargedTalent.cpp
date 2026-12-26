// src: RTTI CDAC_Modifier_SuperChargedTalent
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


class CDAC_Modifier_SuperChargedTalent : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "attackspeed"
    int m_844; // +0x844, str "range"
    float m_848; // +0x848, str "dmg_pct"
    float m_84c; // +0x84c, str "fire_duration"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_SuperChargedTalent::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("attackspeed", 0);
    m_844 = pKV->GetInt("range", 0);
    m_848 = pKV->GetFloat("dmg_pct", 0.0f) * 0.01f;
    m_84c = pKV->GetFloat("fire_duration", 0.0f);
}
