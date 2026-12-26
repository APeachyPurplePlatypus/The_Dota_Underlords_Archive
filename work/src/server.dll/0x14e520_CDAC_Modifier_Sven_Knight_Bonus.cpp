// src: RTTI CDAC_Modifier_Sven_Knight_Bonus
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Sven_Knight_Bonus : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "const"
    char m_844; // +0x844, str "const"
    char unk845[0x3];
    int m_848; // +0x848, str "const"
    char unk84c[0xc];
    int m_858; // +0x858, str "bonus_damage_per_level"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_Sven_Knight_Bonus, m_848) == 0x848, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Sven_Knight_Bonus, m_858) == 0x858, "layout");

void CDAC_Modifier_Sven_Knight_Bonus::OnCreated(KeyValues* pKV)
{
    m_858 = pKV->GetInt("bonus_damage_per_level", 0);
    m_840 = 0x13;
    m_844 = 0x1;
    m_848 = 0x13;
}
