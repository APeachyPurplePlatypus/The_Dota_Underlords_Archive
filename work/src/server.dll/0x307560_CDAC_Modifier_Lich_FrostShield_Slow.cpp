// src: RTTI CDAC_Modifier_Lich_FrostShield_Slow
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Lich_FrostShield_Slow : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "tick_interval"
    int m_844; // +0x844, str "move_slow_pct"
    int m_848; // +0x848, str "attack_slow"
    int m_84c; // +0x84c, str "damage_per_second"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_Lich_FrostShield_Slow::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_844 = pKV->GetInt("move_slow_pct", 0);
    m_848 = pKV->GetInt("attack_slow", 0);
    m_84c = pKV->GetInt("damage_per_second", 0);
    m_840 = pKV->GetFloat("tick_interval", 0.0f);
}
