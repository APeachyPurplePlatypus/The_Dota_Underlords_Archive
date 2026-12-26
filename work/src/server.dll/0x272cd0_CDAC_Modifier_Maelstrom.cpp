// src: RTTI CDAC_Modifier_Maelstrom
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Maelstrom : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "bolt_chance_percentage"
    int m_844; // +0x844, str "bolt_damage"
    int m_848; // +0x848, str "offensive_damage"
    int m_84c; // +0x84c, str "bolt_targets"
    int m_850; // +0x850, str "support_targets"
    int m_854; // +0x854, str "bolt_search_radius"
    int m_858; // +0x858, str "max_bounces_per_unit"
    int m_85c; // +0x85c, str "support_max_bounces_per_unit"
    float m_860; // +0x860, str "chain_delay_time"
    float m_864; // +0x864, str "chain_cooldown"
    float m_868; // +0x868, str "percentage_decrease"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_Maelstrom::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("bolt_chance_percentage", 0);
    m_844 = pKV->GetInt("bolt_damage", 0);
    m_84c = pKV->GetInt("bolt_targets", 0);
    m_850 = pKV->GetInt("support_targets", 0);
    m_848 = pKV->GetInt("offensive_damage", 0);
    m_854 = pKV->GetInt("bolt_search_radius", 0);
    m_860 = pKV->GetFloat("chain_delay_time", 0.0f);
    m_864 = pKV->GetFloat("chain_cooldown", 0.0f);
    m_868 = pKV->GetFloat("percentage_decrease", 0.0f);
    m_858 = pKV->GetInt("max_bounces_per_unit", 0);
    m_85c = pKV->GetInt("support_max_bounces_per_unit", 0);
}
