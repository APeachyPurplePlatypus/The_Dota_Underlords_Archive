#pragma once
// src: RTTI .?AVCDAC_Item_MekansmOld@@ (vtable server.dll:0xd77b60, 279 slots, base CDAC_Item); schema
//      work/schemas/server.dll.json (CDAC_Item_MekansmOld 0x5c0); Spawn server.dll:0x23dbd0 loads the item keys
//      heal_radius, heal_amount, health_trigger_percentage into +0x578.. in this order.
// Owner: worker ab2 (2026-11-29).
#include "dac_item_dtors.h"

class CDAC_Item_MekansmOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x23dbd0
    bool CheckCastCondition() override;                      // slot 236: server.dll:0x23de50
    void OnSpellStart() override;                            // slot 245: server.dll:0x23df50

    CUtlVector<int32_t> m_vecHealRadius;              // +0x578 src: item key "heal_radius"
    CUtlVector<int32_t> m_vecHealAmount;              // +0x590 src: item key "heal_amount"
    CUtlVector<int32_t> m_vecHealthTriggerPercentage; // +0x5a8 src: item key "health_trigger_percentage"
};
static_assert(offsetof(CDAC_Item_MekansmOld, m_vecHealthTriggerPercentage) == 0x5a8, "m_vecHealthTriggerPercentage");
static_assert(sizeof(CDAC_Item_MekansmOld) == 0x5c0, "CDAC_Item_MekansmOld size");
