// src: RTTI CDAC_Modifier_CraniumBasherOld
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_CraniumBasherOld : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "bash_chance"
    float m_844; // +0x844, str "bash_duration"
    int m_848; // +0x848, str "bonus_chance_damage"
    int m_84c; // +0x84c, str "bonus_damage"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_CraniumBasherOld::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("bash_chance", 0);
    m_844 = pKV->GetFloat("bash_duration", 0.0f);
    m_848 = pKV->GetInt("bonus_chance_damage", 0);
    m_84c = pKV->GetInt("bonus_damage", 0);
}
