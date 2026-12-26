// src: RTTI CDAC_Modifier_Tusk_WalrusPunch
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Tusk_WalrusPunch : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "air_time"
    float m_844; // +0x844, str "slow_duration"
    int m_848; // +0x848, str "move_slow"
    int m_84c; // +0x84c, str "attack_slow"
    int m_850; // +0x850, str "critical_damage"
    char unk854[0x4];
    char m_858; // +0x858, str "const"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_Tusk_WalrusPunch, m_858) == 0x858, "layout");

void CDAC_Modifier_Tusk_WalrusPunch::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetFloat("air_time", 0.0f);
    m_844 = pKV->GetFloat("slow_duration", 0.0f);
    m_848 = pKV->GetInt("move_slow", 0);
    m_84c = pKV->GetInt("attack_slow", 0);
    m_850 = pKV->GetInt("critical_damage", 0);
    m_858 = 0x0;
}
