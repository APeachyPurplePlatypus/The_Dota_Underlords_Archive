// src: RTTI CDAC_Modifier_BloodSeeker_BloodRage
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_BloodSeeker_BloodRage : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "self_dmg_pct"
    int m_844; // +0x844, str "heal_pct"
    int m_848; // +0x848, str "attack_speed_bonus_max"
    int m_84c; // +0x84c, str "min_health_pct"
    int m_850; // +0x850, str "radius"
    char m_854; // +0x854, str "const"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_BloodSeeker_BloodRage::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("self_dmg_pct", 0);
    m_844 = pKV->GetInt("heal_pct", 0);
    m_848 = pKV->GetInt("attack_speed_bonus_max", 0);
    m_84c = pKV->GetInt("min_health_pct", 0);
    m_850 = pKV->GetInt("radius", 0);
    m_854 = 0x0;
}
