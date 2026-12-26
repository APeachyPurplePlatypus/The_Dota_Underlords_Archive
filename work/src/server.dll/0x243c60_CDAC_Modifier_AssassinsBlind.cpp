// src: RTTI CDAC_Modifier_AssassinsBlind
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_AssassinsBlind : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "blind_duration"
    int m_844; // +0x844, str "blind_chance"
    int m_848; // +0x848, str "mana_gain_reduction"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_AssassinsBlind::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = (float)pKV->GetInt("blind_duration", 0);
    m_844 = pKV->GetInt("blind_chance", 0);
    m_848 = pKV->GetInt("mana_gain_reduction", 0);
}
