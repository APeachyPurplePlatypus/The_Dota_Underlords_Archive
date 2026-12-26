// src: RTTI CDAC_Modifier_Pangolier_ShieldCrash_Buff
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


class CDAC_Modifier_Pangolier_ShieldCrash_Buff : public CDAC_Modifier {
public:
    char unk840[0x8];
    float m_848; // +0x848, str "jump_duration"
    int m_84c; // +0x84c, str "damage"
    int m_850; // +0x850, str "damage_reduction"
    int m_854; // +0x854, str "radius"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_Pangolier_ShieldCrash_Buff, m_848) == 0x848, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Pangolier_ShieldCrash_Buff, m_84c) == 0x84c, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Pangolier_ShieldCrash_Buff, m_850) == 0x850, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Pangolier_ShieldCrash_Buff, m_854) == 0x854, "layout");

void CDAC_Modifier_Pangolier_ShieldCrash_Buff::OnCreated(KeyValues* pKV)
{
    m_848 = pKV->GetFloat("jump_duration", 0.0f);
    m_84c = pKV->GetInt("damage", 0);
    m_850 = pKV->GetInt("damage_reduction", 0);
    m_854 = pKV->GetInt("radius", 0);
    m_flThinkInterval = m_848;
    m_flThinkTimeAccumulator = 0.0f;
}
