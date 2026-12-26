// src: RTTI CDAC_Modifier_BladeMail
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_BladeMail : public CDAC_Modifier {
public:
    char unk840[0x4];
    int m_844; // +0x844, str "damage_taken_reflect_percentage"
    int m_848; // +0x848, str "offensive_damage_taken_reflect_percentage"
    int m_84c; // +0x84c, str "support_percentage_reflected_aoe"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_BladeMail, m_844) == 0x844, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_BladeMail, m_848) == 0x848, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_BladeMail, m_84c) == 0x84c, "layout");

void CDAC_Modifier_BladeMail::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_844 = pKV->GetInt("damage_taken_reflect_percentage", 0);
    m_848 = pKV->GetInt("offensive_damage_taken_reflect_percentage", 0);
    m_84c = pKV->GetInt("support_percentage_reflected_aoe", 0);
}
