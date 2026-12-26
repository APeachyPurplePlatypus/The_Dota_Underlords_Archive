// src: RTTI CDAC_Modifier_Spiderling_Passive
// server.dll RVA 0x14ed10 (77 bytes)

class CDAC_ModifierDef;
class CModifierKV; // DAC modifier keyvalue block (unattributed this-side type)

// src: FUN_be0a50 — KV int lookup, def in r8d, result eax
int FUN_be0a50(CModifierKV* kv, const char* name, int defaultValue);
// src: FUN_be0910 — KV float lookup, def in xmm2, result xmm0
float FUN_be0910(CModifierKV* kv, const char* name, float defaultValue);

class CDAC_Modifier
{
public:
    virtual ~CDAC_Modifier();

    CDAC_ModifierDef const* m_pDef;   // 0x008
    float m_flData[524];              // 0x010 generic per-modifier KV data block
};

class CDAC_Modifier_Spiderling_Passive : public CDAC_Modifier
{
public:
    int   m_nMissChance;          // 0x840
    float m_flMissChanceDuration; // 0x844

    void ParseKV(CModifierKV* kv);
};

void CDAC_Modifier_Spiderling_Passive::ParseKV(CModifierKV* kv)
{
    m_nMissChance = FUN_be0a50(kv, "miss_chance", 0);
    m_flMissChanceDuration = FUN_be0910(kv, "miss_chance_duration", 0.0f);
}
