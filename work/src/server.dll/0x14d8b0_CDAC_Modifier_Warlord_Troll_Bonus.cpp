// src: RTTI CDAC_Modifier_Warlord_Troll_Bonus
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Warlord_Troll_Bonus : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "const"
    char unk844[0x14];
    int m_858; // +0x858, str "bash_percent"
    float m_85c; // +0x85c, str "bash_duration"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_Warlord_Troll_Bonus, m_858) == 0x858, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Warlord_Troll_Bonus, m_85c) == 0x85c, "layout");

void CDAC_Modifier_Warlord_Troll_Bonus::OnCreated(KeyValues* pKV)
{
    m_858 = pKV->GetInt("bash_percent", 0);
    m_85c = pKV->GetFloat("bash_duration", 0.0f);
    m_840 = 0xc;
}
