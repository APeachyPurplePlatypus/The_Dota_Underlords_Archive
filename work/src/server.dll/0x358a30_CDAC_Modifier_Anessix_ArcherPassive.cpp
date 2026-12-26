// src: RTTI CDAC_Modifier_Anessix_ArcherPassive
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Anessix_ArcherPassive : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "bonus"
    int m_844; // +0x844, str "chance"
    char m_848; // +0x848, str "const"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Anessix_ArcherPassive::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("bonus", 0);
    m_844 = pKV->GetInt("chance", 0);
    m_848 = 0x0;
}
