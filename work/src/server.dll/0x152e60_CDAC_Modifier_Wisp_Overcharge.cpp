// src: RTTI CDAC_Modifier_Wisp_Overcharge
struct ModifierKV; // kv/context object passed in rdx, forwarded to the attr lookup helper

// unattributed helper @ 0xbe0a50: (kv, name, default) -> int value in eax
int GetModifierValue(ModifierKV* kv, const char* name, int defaultVal);

class CDAC_Modifier_Wisp_Overcharge
{
public:
    char m_fields[0x840];      // members before the stat block, untouched here
    int  m_iBonusAttackSpeed;  // +0x840 <- "bonus_attack_speed"
    int  m_iDamageReduction;   // +0x844 <- "damage_reduction"

    void ReadKVValues(ModifierKV* kv);
};

void CDAC_Modifier_Wisp_Overcharge::ReadKVValues(ModifierKV* kv)
{
    m_iBonusAttackSpeed = GetModifierValue(kv, "bonus_attack_speed", 0);
    m_iDamageReduction  = GetModifierValue(kv, "damage_reduction", 0);
}
