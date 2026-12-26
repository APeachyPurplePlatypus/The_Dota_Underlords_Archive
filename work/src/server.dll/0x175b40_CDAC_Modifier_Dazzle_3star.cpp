// src: RTTI CDAC_Modifier_Dazzle_3star + schema CDAC_Modifier (0x840)
// server.dll RVA 0x175b40 (67 bytes)

#include "../../include/source2/dac_modifier.h"

class CDAC_Ability;

// callees (unattributed, server.dll internal):
//   0xbe8010: void (CDAC_Ability*, const char* key, int value)
//   0xbe7f40: void (CDAC_Ability*, const char* key, float value)
void FUN_be8010(CDAC_Ability* ability, const char* key, int value);
void FUN_be7f40(CDAC_Ability* ability, const char* key, float value);

class CDAC_Modifier_Dazzle_3star : public CDAC_Modifier {
public:
    void RefreshAttributes(CDAC_Ability* ability);

    int   m_nNeverDieRange;     // +0x840
    float m_flNeverDieDuration; // +0x844
};
static_assert(offsetof(CDAC_Modifier_Dazzle_3star, m_flNeverDieDuration) == 0x844, "m_flNeverDieDuration offset");

void CDAC_Modifier_Dazzle_3star::RefreshAttributes(CDAC_Ability* ability) {
    FUN_be8010(ability, "bonus_armor", 0);
    FUN_be7f40(ability, "never_die_duration", m_flNeverDieDuration);
}
