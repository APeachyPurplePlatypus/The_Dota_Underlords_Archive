// src: RTTI CDAC_Modifier_Kaya
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Kaya : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "bonus_spell_damage"
    int m_844; // +0x844, str "offensive_bonus_spell_damage"
    int m_848; // +0x848, str "defensive_outgoing_damage_into_shell"
    int m_84c; // +0x84c, str "support_bonus_debuff_duration"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Kaya::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("bonus_spell_damage", 0);
    m_844 = pKV->GetInt("offensive_bonus_spell_damage", 0);
    m_848 = pKV->GetInt("defensive_outgoing_damage_into_shell", 0);
    m_84c = pKV->GetInt("support_bonus_debuff_duration", 0);
}
