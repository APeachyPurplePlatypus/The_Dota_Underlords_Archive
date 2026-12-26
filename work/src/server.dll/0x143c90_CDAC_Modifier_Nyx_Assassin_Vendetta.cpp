// src: RTTI CDAC_Modifier_Nyx_Assassin_Vendetta
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Nyx_Assassin_Vendetta : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "bonus_damage"
    float m_844; // +0x844, str "break_duration"
    int m_848; // +0x848, str "hits_to_trigger"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Nyx_Assassin_Vendetta::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("bonus_damage", 0);
    m_844 = pKV->GetFloat("break_duration", 0.0f);
    m_848 = pKV->GetInt("hits_to_trigger", 0);
}
