// src: RTTI CDAC_Modifier_Razor_StaticLink
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Razor_StaticLink : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "max_stacks"
    int m_844; // +0x844, str "stolen_dmg"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Razor_StaticLink::OnCreated(KeyValues* pKV)
{
    m_844 = pKV->GetInt("stolen_dmg", 0);
    m_840 = pKV->GetInt("max_stacks", 0);
}
