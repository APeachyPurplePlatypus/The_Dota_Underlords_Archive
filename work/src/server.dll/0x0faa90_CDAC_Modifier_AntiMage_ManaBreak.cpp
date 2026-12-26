// src: RTTI CDAC_Modifier_AntiMage_ManaBreak
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_AntiMage_ManaBreak : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "damage_per_burn"
    int m_844; // +0x844, str "mana_per_hit"
    int m_848; // +0x848, str "hype_per_hit"
    int m_84c; // +0x84c, str "bonus_3star_damage"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_AntiMage_ManaBreak::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetFloat("damage_per_burn", 0.0f);
    m_844 = pKV->GetInt("mana_per_hit", 0);
    m_848 = pKV->GetInt("hype_per_hit", 0);
    m_84c = pKV->GetInt("bonus_3star_damage", 0);
}
