// src: RTTI CDAC_Modifier_DragonKnight_SplashAttack
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_DragonKnight_SplashAttack : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "splash_radius"
    int m_844; // +0x844, str "splash_damage_percent"
    float m_848; // +0x848, str "corrosive_breath_duration"
    int m_84c; // +0x84c, str "corrosive_breath_damage"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_DragonKnight_SplashAttack::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("splash_radius", 0);
    m_844 = pKV->GetInt("splash_damage_percent", 0);
    m_84c = pKV->GetInt("corrosive_breath_damage", 0);
    m_848 = pKV->GetFloat("corrosive_breath_duration", 0.0f);
}
