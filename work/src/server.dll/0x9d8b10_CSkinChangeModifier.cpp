// src: RTTI CSkinChangeModifier
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CSkinChangeModifier {
public:
    virtual ~CSkinChangeModifier();
    char unk8[0x18];
    KeyValues* m_pKV;   // +0x20
    char unk28[8];
    int m_30; // str "skin"

    void OnCreated();
};
static_assert(__builtin_offsetof(CSkinChangeModifier, m_pKV) == 0x20, "layout");
static_assert(__builtin_offsetof(CSkinChangeModifier, m_30) == 0x30, "layout");

void CSkinChangeModifier::OnCreated()
{
    m_30 = m_pKV->GetInt("skin", 0);
}
