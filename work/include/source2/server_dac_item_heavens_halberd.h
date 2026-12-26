#pragma once
// src: RTTI .?AVCDAC_Item_HeavensHalberd@@ (vtable server.dll:0xd978a0, 279 slots, base CDAC_Item);
//      schema work/schemas/server.dll.json (CDAC_Item_HeavensHalberd 0x590); item definition "heavens_halberd"
//      (keys disarm_duration, cooldown, evasion_pct); Spawn server.dll:0x26ea50 loads "disarm_duration" into +0x578.
// Owner: worker ab1 (2026-11-29).
#include "dac_item_dtors.h"

class CDAC_Item_HeavensHalberd : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x26ea50
    const char* GetIntrinsicModifierName() override;         // slot 238: server.dll:0x26ea40
    void OnSpellStart() override;                            // slot 245: server.dll:0x26eb80

    CUtlVector<float> m_vecDisarmDuration; // +0x578 src: item key "disarm_duration"
};
static_assert(offsetof(CDAC_Item_HeavensHalberd, m_vecDisarmDuration) == 0x578, "m_vecDisarmDuration");
static_assert(sizeof(CDAC_Item_HeavensHalberd) == 0x590, "CDAC_Item_HeavensHalberd size");
