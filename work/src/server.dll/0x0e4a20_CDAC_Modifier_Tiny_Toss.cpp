// src: RTTI CDAC_Modifier_Tiny_Toss
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
    unsigned long long GetUint64(const char* pFieldName, unsigned long long nDefault);   // -> FUN_be0bd0
};

class CDAC_Modifier {
public:
    char unk0[0x840 - 0];
};

class CDAC_Modifier_Assassin_WolfLeap : public CDAC_Modifier {
public:
    char unk840[0x40];
    void OnCreated(KeyValues* pKV);
};


class CDAC_Modifier_Tiny_Toss : public CDAC_Modifier_Assassin_WolfLeap {
public:
    int m_880; // +0x880, str "damage"
    int m_884; // +0x884, str "damage_radius"
    float m_888; // +0x888, str "stun_duration"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Tiny_Toss::OnCreated(KeyValues* pKV)
{
    CDAC_Modifier_Assassin_WolfLeap::OnCreated(pKV);
    m_880 = pKV->GetInt("damage", 0);
    m_884 = pKV->GetInt("damage_radius", 0);
    m_888 = pKV->GetFloat("stun_duration", 0.0f);
}
