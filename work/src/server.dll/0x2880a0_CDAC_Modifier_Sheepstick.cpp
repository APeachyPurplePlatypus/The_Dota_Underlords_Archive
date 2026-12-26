// src: RTTI CDAC_Modifier_Sheepstick
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Sheepstick : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "sheep_duration"
    int m_844; // +0x844, str "sheep_movement_speed"
    char unk848[0x4];
    int m_84c; // +0x84c, str "offensive_bonus_damage"
    float m_850; // +0x850, str "defensive_sheep_duration"

    void OnRefresh(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_Sheepstick, m_84c) == 0x84c, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Sheepstick, m_850) == 0x850, "layout");

void CDAC_Modifier_Sheepstick::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetFloat("sheep_duration", 0.0f);
    m_844 = pKV->GetInt("sheep_movement_speed", 0);
    m_84c = pKV->GetInt("offensive_bonus_damage", 0);
    m_850 = pKV->GetFloat("defensive_sheep_duration", 0.0f);
}
