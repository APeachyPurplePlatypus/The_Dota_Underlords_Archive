#pragma once
// src: RTTI .?AVCDAC_Ability_Razor_PlasmaField@@ (vtable server.dll:0xd0ff40, 271 slots, base CDAC_Ability);
//      ability definition "razor_plasma_field" (keys speed, radius, damage_min, damage_max); Spawn server.dll:0xf61f0
//      loads the four int lists into +0x538 / +0x550 / +0x568 / +0x580.
// Owner: worker ab1 (2026-11-29).
#include "server_entities.h"

class CDAC_Ability_Razor_PlasmaField : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xf61f0
    bool CheckCastCondition() override;                      // slot 236: server.dll:0xe75c0
    void OnSpellStart() override;                            // slot 245: server.dll:0xf6410

    CUtlVector<int32_t> m_vecSpeed;     // +0x538 src: ability key "speed"
    CUtlVector<int32_t> m_vecRadius;    // +0x550 src: ability key "radius"
    CUtlVector<int32_t> m_vecDamageMin; // +0x568 src: ability key "damage_min"
    CUtlVector<int32_t> m_vecDamageMax; // +0x580 src: ability key "damage_max"
};
static_assert(offsetof(CDAC_Ability_Razor_PlasmaField, m_vecDamageMax) == 0x580, "m_vecDamageMax");
static_assert(sizeof(CDAC_Ability_Razor_PlasmaField) == 0x598, "CDAC_Ability_Razor_PlasmaField size");
