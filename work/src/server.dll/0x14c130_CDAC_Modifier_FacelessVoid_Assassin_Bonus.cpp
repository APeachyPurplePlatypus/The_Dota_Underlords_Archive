// src: RTTI CDAC_Modifier_FacelessVoid_Assassin_Bonus
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_FacelessVoid_Assassin_Bonus : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "const"
    char m_844; // +0x844, str "const"
    char unk845[0x3];
    int m_848; // +0x848, str "const"
    char unk84c[0xc];
    int m_858; // +0x858, str "dodge_chance_pct_per_level"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_FacelessVoid_Assassin_Bonus, m_848) == 0x848, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_FacelessVoid_Assassin_Bonus, m_858) == 0x858, "layout");

void CDAC_Modifier_FacelessVoid_Assassin_Bonus::OnCreated(KeyValues* pKV)
{
    m_840 = 0xf;
    m_844 = 0x1;
    m_848 = 0xf;
    m_858 = pKV->GetInt("dodge_chance_pct_per_level", 0);
}
