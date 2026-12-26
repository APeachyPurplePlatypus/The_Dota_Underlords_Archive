// src: RTTI CDAC_Modifier_Dazzle_3star + schema CDAC_Modifier (0x840)
// server.dll RVA 0x175c70 (82 bytes) — reads the never-die KV params into the
// tail of the modifier layout (+0x840 int range, +0x844 float duration).

#include "../../include/source2/dac_modifier.h"

class KeyValues
{
public:
    int   GetInt(const char* pFieldName, int defaultValue);
    float GetFloat(const char* pFieldName, float defaultValue);
};

class CDAC_Modifier_Dazzle_3star : public CDAC_Modifier
{
public:
    virtual void ParseKV(KeyValues* pKV);

    int   m_nNeverDieRange;     // +0x840
    float m_flNeverDieDuration; // +0x844
};
static_assert(offsetof(CDAC_Modifier_Dazzle_3star, m_nNeverDieRange) == 0x840, "m_nNeverDieRange offset");
static_assert(offsetof(CDAC_Modifier_Dazzle_3star, m_flNeverDieDuration) == 0x844, "m_flNeverDieDuration offset");

void CDAC_Modifier_Dazzle_3star::ParseKV(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_nNeverDieRange = pKV->GetInt("never_die_range", 0);
    m_flNeverDieDuration = pKV->GetFloat("never_die_duration", 0.0f);
}
