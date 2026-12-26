// src: RTTI CDAC_Modifier_Jull_BeeftronDot (vtable slot 68 = OnCreated); str "dot_duration", "dps", "tick_interval"
// The class has no schema entry: the derived fields are named after the keyvalues they are read from.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include <math.h>
#include "../../include/source2/dac_modifier.h"

class KeyValues {
public:
    float GetFloat(const char* pszKeyName, float flDefault); // src: server.dll:0xbe0910
};

class CDAC_Modifier_Jull_BeeftronDot : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // vtable slot 68 (+0x220)

    float m_flDotDuration;   // +0x840 (src: str "dot_duration")
    float m_flDps;           // +0x844 (src: str "dps")
    float m_flTickInterval;  // +0x848 (src: str "tick_interval")
    float m_flDamagePerTick; // +0x84c
    int32_t m_nTicks;        // +0x850
};
static_assert(offsetof(CDAC_Modifier_Jull_BeeftronDot, m_flDotDuration) == 0x840, "m_flDotDuration");
static_assert(offsetof(CDAC_Modifier_Jull_BeeftronDot, m_nTicks) == 0x850, "m_nTicks");

// server.dll:0x397ed0 (206 B)
void CDAC_Modifier_Jull_BeeftronDot::OnCreated(KeyValues* pKV) {
    m_flDotDuration = pKV->GetFloat("dot_duration", 0.0f);
    m_flDps = pKV->GetFloat("dps", 0.0f);
    m_flTickInterval = pKV->GetFloat("tick_interval", 0.0f);
    m_nTicks = (int32_t)floorf(m_flDotDuration / m_flTickInterval);
    m_flDamagePerTick = m_flDps * m_flTickInterval;
    // start the interval think
    m_flThinkInterval = m_flTickInterval;
    m_flThinkTimeAccumulator = 0.0f;
}
