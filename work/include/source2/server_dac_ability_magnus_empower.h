#pragma once
// src: RTTI .?AVCDAC_Ability_Magnus_Empower@@ (vtable server.dll:0xce7070, 271 slots, base CDAC_Ability);
//      schema work/schemas/server.dll.json (CDAC_Ability_Magnus_Empower 0x580); ability keys duration,
//      bonus_damage_pct, cleave_damage_pct; Spawn server.dll:0x156640 loads them into +0x538 (float list),
//      +0x550 and +0x568 (int lists).
// Owner: worker ab1 (2026-11-29).
#include "server_entities.h"

class CDAC_Ability_Magnus_Empower : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x156640
    void* FindBestTarget() override;                         // slot 218: server.dll:0x1562d0
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;        // slot 219: server.dll:0x1564f0
    void OnSpellStart() override;                            // slot 245: server.dll:0x1567f0

    CUtlVector<float> m_vecDuration;          // +0x538 src: ability key "duration"
    CUtlVector<int32_t> m_vecBonusDamagePct;  // +0x550 src: ability key "bonus_damage_pct"
    CUtlVector<int32_t> m_vecCleaveDamagePct; // +0x568 src: ability key "cleave_damage_pct"
};
static_assert(offsetof(CDAC_Ability_Magnus_Empower, m_vecCleaveDamagePct) == 0x568, "m_vecCleaveDamagePct");
static_assert(sizeof(CDAC_Ability_Magnus_Empower) == 0x580, "CDAC_Ability_Magnus_Empower size");
