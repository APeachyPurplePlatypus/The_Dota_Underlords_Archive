// src: RTTI CDAC_Modifier_StonehallCloak
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_StonehallCloak : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "hp_per_kill"
    int m_844; // +0x844, str "defensive_hp_per_kill"
    int m_848; // +0x848, str "offensive_dmg_each_kill"
    int m_84c; // +0x84c, str "support_kill_threshold"
    int m_850; // +0x850, str "support_bonus_armor"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_StonehallCloak::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("hp_per_kill", 0);
    m_844 = pKV->GetInt("defensive_hp_per_kill", 0);
    m_848 = pKV->GetInt("offensive_dmg_each_kill", 0);
    m_84c = pKV->GetInt("support_kill_threshold", 0);
    m_850 = pKV->GetInt("support_bonus_armor", 0);
}
