// src: RTTI CDAC_Modifier_LoneDruid_SpiritBear_Entangle
// server.dll RVA 0x119950, 77 bytes.
// Body: this=rcx (modifier), kv=rdx (KeyValues*). Reads "chance" as int
// (default 0 in r8d) -> this+0x840, "stun_duration" as float (default 0.0f
// in xmm2) -> this+0x844.

class KeyValues
{
public:
    int   GetInt(const char* keyName, int defaultValue);
    float GetFloat(const char* keyName, float defaultValue);
};

class CDAC_Modifier_LoneDruid_SpiritBear_Entangle
{
public:
    unsigned m_nModifierState[528]; // inherited CDAC_Modifier state, 0x000-0x83f
    int      m_iChance;             // 0x840
    float    m_flStunDuration;      // 0x844

    void ParseKeyValues(KeyValues* kv);
};

void CDAC_Modifier_LoneDruid_SpiritBear_Entangle::ParseKeyValues(KeyValues* kv)
{
    m_iChance        = kv->GetInt("chance", 0);
    m_flStunDuration = kv->GetFloat("stun_duration", 0.0f);
}
