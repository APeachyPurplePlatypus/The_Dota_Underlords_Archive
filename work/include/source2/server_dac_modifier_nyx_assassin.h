#pragma once
#include "dac_modifier.h"
#include "server_dac_modifier_simple_vanish.h"

class KeyValues;

// src: RTTI CDAC_Modifier_Nyx_Assassin_Vendetta, factory at server.dll:0x00b130
// Fields from OnCreated (0x143c90) and OnAttackLanded (0x143d20).
class CDAC_Modifier_Nyx_Assassin_Vendetta : public CDAC_Modifier {
public:
    int m_nBonusDamage;
    float m_flBreakDuration;
    int m_nHitsToTrigger;
    bool m_bTriggered;
    int m_nHits;
};
static_assert(offsetof(CDAC_Modifier_Nyx_Assassin_Vendetta, m_bTriggered) == 0x84c, "Vendetta trigger");

// src: RTTI CDAC_Modifier_Assassin_NyxAssassin (base CDAC_Modifier_Assassin_SimpleVanish); size from the factory server.dll:0x1e5ac0
class CDAC_Modifier_Assassin_NyxAssassin : public CDAC_Modifier_Assassin_SimpleVanish {
public:
    void OnCreated(KeyValues* pKV) override;
};
