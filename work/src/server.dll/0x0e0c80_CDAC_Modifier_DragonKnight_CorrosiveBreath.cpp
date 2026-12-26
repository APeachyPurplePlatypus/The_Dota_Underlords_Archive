// src: RTTI CDAC_Modifier_DragonKnight_CorrosiveBreath + schema CDAC_Modifier (0x840)
// server.dll RVA 0x0e0c80 (77 bytes)

#include "../../include/source2/dac_modifier.h"

class KeyValues;

// Unattributed KV helpers (server.dll 0xbe0910 / 0xbe0a50).
float GetFloatValue(KeyValues* kv, const char* pName, float flDefault);
int GetIntValue(KeyValues* kv, const char* pName, int nDefault);

class CDAC_Modifier_DragonKnight_CorrosiveBreath : public CDAC_Modifier
{
public:
    void ParseParams(KeyValues* kv);

    float m_flCorrosiveBreathDuration; // +0x840
    int m_iCorrosiveBreathDamage;      // +0x844
};
static_assert(offsetof(CDAC_Modifier_DragonKnight_CorrosiveBreath, m_flCorrosiveBreathDuration) == 0x840, "m_flCorrosiveBreathDuration offset");
static_assert(offsetof(CDAC_Modifier_DragonKnight_CorrosiveBreath, m_iCorrosiveBreathDamage) == 0x844, "m_iCorrosiveBreathDamage offset");

void CDAC_Modifier_DragonKnight_CorrosiveBreath::ParseParams(KeyValues* kv)
{
    m_flCorrosiveBreathDuration = GetFloatValue(kv, "corrosive_breath_duration", 0.0f);
    m_iCorrosiveBreathDamage = GetIntValue(kv, "corrosive_breath_damage", 0);
}
