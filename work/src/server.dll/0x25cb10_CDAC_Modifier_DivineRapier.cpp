// src: RTTI CDAC_Modifier_DivineRapier
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_DivineRapier : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "attack_damage"
    int m_844; // +0x844, str "bonus_damage"
    float m_848; // +0x848, str "defensive_unstoppable_duration"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_DivineRapier::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("attack_damage", 0);
    m_844 = pKV->GetInt("bonus_damage", 0);
    m_848 = pKV->GetFloat("defensive_unstoppable_duration", 0.0f);
}
