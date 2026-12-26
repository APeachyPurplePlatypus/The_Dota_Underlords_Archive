#pragma once
// src: RTTI .?AVCDAC_Ability_Terrorblade_3star@@ (vtable server.dll:0xcdacc8, 271 slots, base CDAC_Ability);
//      ability definition "terrorblade_3star" (keys duration, damage_bonus_pct); Spawn server.dll:0x172820 loads
//      "duration" into +0x538 (float list) and "damage_bonus_pct" into +0x550 (int list).
// Owner: worker ab1 (2026-11-29).
#include "server_entities.h"

class CDAC_Ability_Terrorblade_3star : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x172820
    bool CheckCastCondition() override;                      // slot 236: server.dll:0x172950
    void OnSpellStart() override;                            // slot 245: server.dll:0x1729f0

    CUtlVector<float> m_vecDuration;         // +0x538 src: ability key "duration"
    CUtlVector<int32_t> m_vecDamageBonusPct; // +0x550 src: ability key "damage_bonus_pct"
};
static_assert(offsetof(CDAC_Ability_Terrorblade_3star, m_vecDamageBonusPct) == 0x550, "m_vecDamageBonusPct");
static_assert(sizeof(CDAC_Ability_Terrorblade_3star) == 0x568, "CDAC_Ability_Terrorblade_3star size");
