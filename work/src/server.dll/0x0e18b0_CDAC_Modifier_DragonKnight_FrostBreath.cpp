// src: RTTI CDAC_Modifier_DragonKnight_FrostBreath
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_DragonKnight_FrostBreath : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "frost_duration"
    float m_844; // +0x844, str "frost_aoe"
    int m_848; // +0x848, str "frost_bonus_movement_speed"
    int m_84c; // +0x84c, str "frost_bonus_attack_speed"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_DragonKnight_FrostBreath::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetFloat("frost_duration", 0.0f);
    m_844 = (float)pKV->GetInt("frost_aoe", 0);
    m_848 = pKV->GetInt("frost_bonus_movement_speed", 0);
    m_84c = pKV->GetInt("frost_bonus_attack_speed", 0);
}
