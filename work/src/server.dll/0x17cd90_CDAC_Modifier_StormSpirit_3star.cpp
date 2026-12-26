// src: RTTI CDAC_Modifier_StormSpirit_3star
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_StormSpirit_3star : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "damage"
    int m_844; // +0x844, str "attack_speed_loss"
    float m_848; // +0x848, str "slow_duration"
    int m_84c; // +0x84c, str "charges"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_StormSpirit_3star::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("damage", 0);
    m_844 = pKV->GetInt("attack_speed_loss", 0);
    m_848 = pKV->GetFloat("slow_duration", 0.0f);
    m_84c = pKV->GetInt("charges", 0);
}
