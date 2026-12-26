// src: RTTI CDAC_Modifier_Desolator
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Desolator : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "debuff_duration"
    int m_844; // +0x844, str "target_armor"
    int m_848; // +0x848, str "offensive_target_armor"
    int m_84c; // +0x84c, str "defensive_armor"
    int m_850; // +0x850, str "support_armor_per_hit"
    int m_854; // +0x854, str "support_offensive_armor_per_hit"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_Desolator::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("debuff_duration", 0);
    m_844 = pKV->GetInt("target_armor", 0);
    m_848 = pKV->GetInt("offensive_target_armor", 0);
    m_84c = pKV->GetInt("defensive_armor", 0);
    m_850 = pKV->GetInt("support_armor_per_hit", 0);
    m_854 = pKV->GetInt("support_offensive_armor_per_hit", 0);
}
