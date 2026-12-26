#pragma once
// src: RTTI .?AVCDAC_DoomBringer_Doom@@ (vtable server.dll:0xd02ac0, 271 slots, base CDAC_Ability); schema
//      work/schemas/server.dll.json (CDAC_DoomBringer_Doom 0x568); ability definition "doom_bringer_doom" (keys
//      duration, damage); Spawn server.dll:0x11aae0 loads "damage" into +0x538 (int list) and "duration" into
//      +0x550 (float list).
// Owner: worker ab2 (2026-11-29).
#include "server_entities.h"

class CDAC_DoomBringer_Doom : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x11aae0
    void* FindBestTarget() override;                         // slot 218: server.dll:0x11af60
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;        // slot 219: server.dll:0x11b0f0
    void OnSpellStart() override;                            // slot 245: server.dll:0x11ac10

    CUtlVector<int32_t> m_vecDamage; // +0x538 src: ability key "damage"
    CUtlVector<float> m_vecDuration; // +0x550 src: ability key "duration"
};
static_assert(offsetof(CDAC_DoomBringer_Doom, m_vecDuration) == 0x550, "m_vecDuration");
static_assert(sizeof(CDAC_DoomBringer_Doom) == 0x568, "CDAC_DoomBringer_Doom size");
