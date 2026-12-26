#pragma once
// src: RTTI .?AVCDAC_Ability_Abaddon_AphoticShield@@ (vtable server.dll:0xcfcd20, 271 slots, base CDAC_Ability);
//      schema work/schemas/server.dll.json (CDAC_Ability_Abaddon_AphoticShield); Spawn server.dll:0x126c10 loads
//      "duration" into +0x538 and "damage_absorb" into +0x550 (float lists) and "radius" into +0x568 (int list).
// Owner: worker ab2 (2026-11-29).
#include "server_entities.h"

class CDAC_Ability_Abaddon_AphoticShield : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x126c10
    void* FindBestTarget() override;                         // slot 218: server.dll:0x127250
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;        // slot 219: server.dll:0x127520
    void OnSpellStart() override;                            // slot 245: server.dll:0x126dc0

    CUtlVector<float> m_vecDuration;     // +0x538 src: ability key "duration"
    CUtlVector<float> m_vecDamageAbsorb; // +0x550 src: ability key "damage_absorb"
    CUtlVector<int32_t> m_vecRadius;     // +0x568 src: ability key "radius"
};
static_assert(offsetof(CDAC_Ability_Abaddon_AphoticShield, m_vecRadius) == 0x568, "m_vecRadius");
static_assert(sizeof(CDAC_Ability_Abaddon_AphoticShield) == 0x580, "CDAC_Ability_Abaddon_AphoticShield size");
