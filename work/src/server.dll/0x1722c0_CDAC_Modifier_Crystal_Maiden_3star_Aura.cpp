// src: RTTI (.?AVCDAC_Modifier_Crystal_Maiden_3star_Aura@@ in server.dll:0x1722c0, 256 B)
//      schema CDAC_NPC::m_nUnitState64 (+0x450), MODIFIER_STATE_PASSIVES_DISABLED (26), CDAC_NPC::m_nRank (+0x470)
// Reuses dac_modifier_events.h (GetModifierParent, GetModifierCaster, HasModifierState).

#include "dac_modifier_events.h"

class IDACGameRulesCombatState {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual bool IsInCombat(); // slot 5 (+0x28)
};

class CDACGameRulesWithCombat {
public:
    uint8_t m_Opaque00[0xb58];               // +0x00..+0xb58 // RULE-EXCEPTION: filler-member, opaque CDACGameRules prefix before combat state (+0xb58)
    IDACGameRulesCombatState* m_pCombatState; // +0xb58
};

extern CDACGameRulesWithCombat* g_pDACGameRulesCombat; // src: server.dll:0x12b5fc0

class CDAC_Modifier_Crystal_Maiden_3star_Aura : public CDAC_Modifier {
public:
    int32_t GetAuraSearchType(); // src: server.dll:0x1722c0 (guess name: returns 8 when active, -1 otherwise)
};

// server.dll:0x1722c0 (256 B)
int32_t CDAC_Modifier_Crystal_Maiden_3star_Aura::GetAuraSearchType() {
    CDAC_NPC* pParent = GetModifierParent(this);
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED)) {
        return -1;
    }
    if (!g_pDACGameRulesCombat->m_pCombatState->IsInCombat()) {
        return -1;
    }
    CDAC_NPC* pCaster = GetModifierCaster(this);
    if (pCaster->m_nRank == 3) {
        return 8;
    }
    return -1;
}
