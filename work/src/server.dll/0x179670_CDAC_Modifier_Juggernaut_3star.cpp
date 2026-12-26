// src: RTTI (.?AVCDAC_Modifier_Juggernaut_3star@@ in server.dll:0x179670, 176 B)
// src: str "bonus_hp" (server.dll:0xd2c488)
// src: guess - WriteBonusHpProperty (writes scaled bonus_hp integer value to keyvalues)

#include "include/dac_modifier_events.h"

extern void SetKeyValueInt(void* pKV, const char* pszKey, int32_t nValue); // src: server.dll:0xbe8010

class CDAC_Modifier_Juggernaut_3star : public CDAC_Modifier {
public:
    int32_t m_nBonusHpPct; // +0x840

    void WriteBonusHpProperty(void* pKV); // src: server.dll:0x179670 (176 B)
};
static_assert(offsetof(CDAC_Modifier_Juggernaut_3star, m_nBonusHpPct) == 0x840, "m_nBonusHpPct");

void CDAC_Modifier_Juggernaut_3star::WriteBonusHpProperty(void* pKV) {
    CDAC_NPC* pParent = GetModifierParent(this);
    using Fn = int32_t (*)(CDAC_NPC*);
    auto* pVtbl = *reinterpret_cast<Fn* const*>(pParent);
    int32_t nBase = pVtbl[0x520 / 8](pParent);
    int32_t nBonus = static_cast<int32_t>(static_cast<float>(m_nBonusHpPct) * static_cast<float>(nBase) * 0.01f);
    SetKeyValueInt(pKV, "bonus_hp", nBonus);
}
