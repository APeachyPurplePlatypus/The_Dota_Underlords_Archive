// src: RTTI CDAC_Modifier_Kunkka_3star
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Kunkka_3star : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "damage"
    int m_844; // +0x844, str "cleave_pct"
    int m_848; // +0x848, str "number"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Kunkka_3star::OnCreated(KeyValues* pKV)
{
    m_848 = pKV->GetInt("number", 0);
    m_840 = pKV->GetInt("damage", 0);
    m_844 = pKV->GetInt("cleave_pct", 0);
}
