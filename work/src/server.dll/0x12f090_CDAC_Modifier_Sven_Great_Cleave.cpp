// src: RTTI CDAC_Modifier_Sven_Great_Cleave
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Sven_Great_Cleave : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "cleave_starting_width"
    int m_844; // +0x844, str "cleave_ending_width"
    int m_848; // +0x848, str "cleave_distance"
    int m_84c; // +0x84c, str "great_cleave_damage"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Sven_Great_Cleave::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("cleave_starting_width", 0);
    m_844 = pKV->GetInt("cleave_ending_width", 0);
    m_848 = pKV->GetInt("cleave_distance", 0);
    m_84c = pKV->GetInt("great_cleave_damage", 0);
}
