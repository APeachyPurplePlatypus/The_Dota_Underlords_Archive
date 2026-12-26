// src: RTTI CDAC_Modifier_BlackKingBar
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
    unsigned long long GetUint64(const char* pFieldName, unsigned long long nDefault);   // -> FUN_be0bd0
};

class CDAC_Modifier {
public:
    char unk0[0x90 - 0];
    float m_flThinkInterval;          // +0x90
    float m_flThinkTimeAccumulator;   // +0x94
    char unk98[0x840 - 0x98];
};
static_assert(__builtin_offsetof(CDAC_Modifier, m_flThinkInterval) == 0x90, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier, m_flThinkTimeAccumulator) == 0x94, "layout");


class CDAC_Modifier_BlackKingBar : public CDAC_Modifier {
public:
    char unk840[0x4];
    int m_844; // +0x844, str "mana_trigger_percentage"
    float m_848; // +0x848, str "magic_immune_duration"
    int m_84c; // +0x84c, str "attack_damage"
    int m_850; // +0x850, str "offensive_attack_damage"
    int m_854; // +0x854, str "defensive_debuff_resist"
    float m_858; // +0x858, str "support_bonus_duration"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_BlackKingBar, m_844) == 0x844, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_BlackKingBar, m_848) == 0x848, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_BlackKingBar, m_84c) == 0x84c, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_BlackKingBar, m_850) == 0x850, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_BlackKingBar, m_854) == 0x854, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_BlackKingBar, m_858) == 0x858, "layout");

void CDAC_Modifier_BlackKingBar::OnCreated(KeyValues* pKV)
{
    m_84c = pKV->GetInt("attack_damage", 0);
    m_844 = pKV->GetInt("mana_trigger_percentage", 0);
    m_848 = pKV->GetFloat("magic_immune_duration", 0.0f);
    m_850 = pKV->GetInt("offensive_attack_damage", 0);
    m_854 = pKV->GetInt("defensive_debuff_resist", 0);
    m_858 = pKV->GetFloat("support_bonus_duration", 0.0f);
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
}
