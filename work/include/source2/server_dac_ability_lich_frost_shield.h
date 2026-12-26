#pragma once
// src: RTTI .?AVCDAC_Ability_Lich_FrostShield@@ (base CDAC_Ability, 271 slots); schema
//      work/schemas/server.dll.json (CDAC_Ability_Lich_FrostShield 0x5e0); Spawn server.dll:0x305e20 loads the
//      ability keys duration / tick_interval (float lists) and damage_per_second / move_slow_pct / attack_slow /
//      radius / damage_resist_pct (int lists) into +0x538..+0x5c8.
// Owner: worker ab1 (2026-11-29).
#include "server_entities.h"

class CDAC_Ability_Lich_FrostShield : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x305e20
    void* FindBestTarget() override;                         // slot 218: server.dll:0x306190
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;        // slot 219: server.dll:0x127520
    void OnSpellStart() override;                            // slot 245: server.dll:0x306640

    CUtlVector<float> m_vecDuration;          // +0x538 src: ability key "duration"
    CUtlVector<float> m_vecTickInterval;      // +0x550 src: ability key "tick_interval"
    CUtlVector<int32_t> m_vecDamagePerSecond; // +0x568 src: ability key "damage_per_second"
    CUtlVector<int32_t> m_vecMoveSlowPct;     // +0x580 src: ability key "move_slow_pct"
    CUtlVector<int32_t> m_vecAttackSlow;      // +0x598 src: ability key "attack_slow"
    CUtlVector<int32_t> m_vecRadius;          // +0x5b0 src: ability key "radius"
    CUtlVector<int32_t> m_vecDamageResistPct; // +0x5c8 src: ability key "damage_resist_pct"
};
static_assert(offsetof(CDAC_Ability_Lich_FrostShield, m_vecDamageResistPct) == 0x5c8, "m_vecDamageResistPct");
static_assert(sizeof(CDAC_Ability_Lich_FrostShield) == 0x5e0, "CDAC_Ability_Lich_FrostShield size");
