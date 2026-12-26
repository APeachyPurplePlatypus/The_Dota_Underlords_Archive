// src: RTTI CDAC_Modifier_Maelstrom_Rot1
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Maelstrom_Rot1 : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "bolt_chance_percentage"
    int m_844; // +0x844, str "bolt_damage"
    int m_848; // +0x848, str "bolt_targets"
    int m_84c; // +0x84c, str "bolt_search_radius"
    int m_850; // +0x850, str "max_bounces_per_unit"
    float m_854; // +0x854, str "chain_delay_time"
    float m_858; // +0x858, str "chain_cooldown"
    int m_85c; // +0x85c, str "summon_damage_increase"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_Maelstrom_Rot1::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("bolt_chance_percentage", 0);
    m_844 = pKV->GetInt("bolt_damage", 0);
    m_848 = pKV->GetInt("bolt_targets", 0);
    m_84c = pKV->GetInt("bolt_search_radius", 0);
    m_854 = pKV->GetFloat("chain_delay_time", 0.0f);
    m_858 = pKV->GetFloat("chain_cooldown", 0.0f);
    m_850 = pKV->GetInt("max_bounces_per_unit", 0);
    m_85c = pKV->GetInt("summon_damage_increase", 0);
}
