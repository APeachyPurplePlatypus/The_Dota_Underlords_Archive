#pragma once
// src: RTTI .?AVCDAC_Item_Mekansm@@ (vtable server.dll:0xd915e0, 279 slots, base CDAC_Item); schema
//      work/schemas/server.dll.json (CDAC_Item_Mekansm 0x608); Spawn server.dll:0x278ac0 loads the item keys
//      heal_radius, heal_amount, defensive_heal_amount, offensive_aspd, offensive_duration, health_trigger_percentage into +0x578.. in this order.
// Owner: worker ab2 (2026-11-29).
#include "dac_item_dtors.h"

class CDAC_Item_Mekansm : public CDAC_Item {
public:
    CDAC_Item_Mekansm(); // server.dll:0x279c90
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x278ac0
    bool CheckCastCondition() override;                      // slot 236: server.dll:0x278ea0
    void OnSpellStart() override;                            // slot 245: server.dll:0x278fa0

    CUtlVector<int32_t> m_vecHealRadius; // +0x578 src: item key "heal_radius"
    CUtlVector<int32_t> m_vecHealAmount; // +0x590 src: item key "heal_amount"
    CUtlVector<int32_t> m_vecDefensiveHealAmount; // +0x5a8 src: item key "defensive_heal_amount"
    CUtlVector<int32_t> m_vecOffensiveAspd; // +0x5c0 src: item key "offensive_aspd"
    CUtlVector<float> m_vecOffensiveDuration; // +0x5d8 src: item key "offensive_duration"
    CUtlVector<int32_t> m_vecHealthTriggerPercentage; // +0x5f0 src: item key "health_trigger_percentage"
};
static_assert(offsetof(CDAC_Item_Mekansm, m_vecHealthTriggerPercentage) == 0x5f0, "m_vecHealthTriggerPercentage");
static_assert(sizeof(CDAC_Item_Mekansm) == 0x608, "CDAC_Item_Mekansm size");
