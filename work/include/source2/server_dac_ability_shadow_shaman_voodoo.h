#pragma once
// src: RTTI .?AVCDAC_Ability_ShadowShamanVoodoo@@ (vtable server.dll:0xcfbc20, 271 slots, base CDAC_Ability);
//      schema work/schemas/server.dll.json (CDAC_Ability_ShadowShamanVoodoo 0x570); ability keys movespeed,
//      duration; Spawn server.dll:0x12a1d0 loads "movespeed" into +0x538 (int list) and "duration" into +0x550
//      (float list).
// Owner: worker ab1 (2026-11-29).
#include "server_entities.h"

class CDAC_Ability_ShadowShamanVoodoo : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x12a1d0
    void* FindBestTarget() override;                         // slot 218: server.dll:0x12a3c0
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;        // slot 219: server.dll:0x12a300
    void OnSpellStart() override;                            // slot 245: server.dll:0x12a560

    CUtlVector<int32_t> m_vecMoveSpeed; // +0x538 src: ability key "movespeed"
    CUtlVector<float> m_vecDuration;    // +0x550 src: ability key "duration"
    CDAC_NPC* m_pLastTarget;            // +0x568 guess: name; OnSpellStart stores the unit it hexes (0x12a61f)
};
static_assert(offsetof(CDAC_Ability_ShadowShamanVoodoo, m_pLastTarget) == 0x568, "m_pLastTarget");
static_assert(sizeof(CDAC_Ability_ShadowShamanVoodoo) == 0x570, "CDAC_Ability_ShadowShamanVoodoo size");
