// src: RTTI CDAC_Modifier_Anessix_DemonicBoost
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Anessix_DemonicBoost : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "chance"
    int m_844; // +0x844, str "num_attacks"
    int m_848; // +0x848, str "bonus_attack_speed"
    int m_84c; // +0x84c, str "const"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Anessix_DemonicBoost::OnCreated(KeyValues* pKV)
{
    m_84c = 0xffffffff;
    m_840 = pKV->GetInt("chance", 0);
    m_844 = pKV->GetInt("num_attacks", 0);
    m_848 = pKV->GetInt("bonus_attack_speed", 0);
}
