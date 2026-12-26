// src: RTTI CDAC_Modifier_Shaman_Conversion
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Shaman_Conversion : public CDAC_Modifier {
public:
    char unk840[0x18];
    int m_858; // +0x858, str "hops"
    int m_85c; // +0x85c, str "percent_chance"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_Shaman_Conversion, m_858) == 0x858, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Shaman_Conversion, m_85c) == 0x85c, "layout");

void CDAC_Modifier_Shaman_Conversion::OnCreated(KeyValues* pKV)
{
    m_858 = pKV->GetInt("hops", 0);
    m_85c = pKV->GetInt("percent_chance", 0);
}
