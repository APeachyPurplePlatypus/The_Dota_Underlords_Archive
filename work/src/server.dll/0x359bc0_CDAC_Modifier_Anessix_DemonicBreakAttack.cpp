// src: RTTI CDAC_Modifier_Anessix_DemonicBreakAttack
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Anessix_DemonicBreakAttack : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "break_duration"
    int m_844; // +0x844, str "chance"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Anessix_DemonicBreakAttack::OnCreated(KeyValues* pKV)
{
    m_844 = pKV->GetInt("chance", 0);
    m_840 = pKV->GetFloat("break_duration", 0.0f);
}
