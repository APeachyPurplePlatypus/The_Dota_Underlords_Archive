// src: RTTI CInventoryIconModifier
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CInventoryIconModifier {
public:
    virtual ~CInventoryIconModifier();
    char unk8[0x18];
    KeyValues* m_pKV;   // +0x20
    char unk28[8];
    int m_30; // str "force_display"

    void OnCreated();
};
static_assert(__builtin_offsetof(CInventoryIconModifier, m_pKV) == 0x20, "layout");
static_assert(__builtin_offsetof(CInventoryIconModifier, m_30) == 0x30, "layout");

void CInventoryIconModifier::OnCreated()
{
    m_30 = m_pKV->GetInt("force_display", 0);
}
