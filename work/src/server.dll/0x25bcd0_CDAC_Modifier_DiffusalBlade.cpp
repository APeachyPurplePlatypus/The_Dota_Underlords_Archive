// src: RTTI CDAC_Modifier_DiffusalBlade
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_DiffusalBlade : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "damage_per_burn"
    int m_844; // +0x844, str "mana_per_hit"
    int m_848; // +0x848, str "offensive_bonus_burn"
    float m_84c; // +0x84c, str "defensive_burn_amp"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_DiffusalBlade::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("damage_per_burn", 0);
    m_844 = pKV->GetInt("mana_per_hit", 0);
    m_848 = pKV->GetInt("offensive_bonus_burn", 0);
    m_84c = pKV->GetFloat("defensive_burn_amp", 0.0f);
}
