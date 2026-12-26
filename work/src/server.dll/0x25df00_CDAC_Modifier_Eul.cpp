// src: RTTI CDAC_Modifier_Eul
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Eul : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "eul_duration"
    int m_844; // +0x844, str "mana_per_second"
    float m_848; // +0x848, str "support_duration"
    int m_84c; // +0x84c, str "offensive_damage"
    int m_850; // +0x850, str "support_aspd_slow"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_Eul::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_848 = pKV->GetFloat("support_duration", 0.0f);
    m_840 = pKV->GetFloat("eul_duration", 0.0f);
    m_844 = pKV->GetInt("mana_per_second", 0);
    m_84c = pKV->GetInt("offensive_damage", 0);
    m_850 = pKV->GetInt("support_aspd_slow", 0);
}
