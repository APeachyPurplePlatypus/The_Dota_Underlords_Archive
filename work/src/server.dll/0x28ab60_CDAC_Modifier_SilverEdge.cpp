// src: RTTI CDAC_Modifier_SilverEdge
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_SilverEdge : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "break_duration"
    int m_844; // +0x844, str "offensive_damage"
    int m_848; // +0x848, str "attack_speed"
    int m_84c; // +0x84c, str "bonus_health"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_SilverEdge::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_844 = pKV->GetInt("offensive_damage", 0);
    m_840 = pKV->GetFloat("break_duration", 0.0f);
    m_848 = pKV->GetInt("attack_speed", 0);
    m_84c = pKV->GetInt("bonus_health", 0);
}
