// src: RTTI CDAC_Modifier_GrannyLizard_Shotgun_Counter
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_GrannyLizard_Shotgun_Counter : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "const"
    int m_844; // +0x844, str "shotgun_frequency"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_GrannyLizard_Shotgun_Counter::OnCreated(KeyValues* pKV)
{
    m_840 = 0x0;
    m_844 = pKV->GetInt("shotgun_frequency", 0);
}
