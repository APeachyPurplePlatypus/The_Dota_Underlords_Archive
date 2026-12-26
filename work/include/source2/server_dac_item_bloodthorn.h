#pragma once
// src: RTTI (.?AVCDAC_Item_Bloodthorn@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Item_Bloodthorn 0x620 [0 fields], base CDAC_Item 0x578);
//      reads dac_item_dtors.h and server_entities.h read-only.
// Standalone Source 2 server CDAC_Item_Bloodthorn header.

#include <stddef.h>
#include <stdint.h>

#include "dac_item_dtors.h"

// ---- CDAC_Item_Bloodthorn (schema server.dll.json: sizeof 0x620, 0 fields, base CDAC_Item 0x578) ----
class CDAC_Item_Bloodthorn : public CDAC_Item {
public:
    CDAC_Item_Bloodthorn(); // server.dll:0x234440
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x232fd0; the lists are named after the keys that it loads
    float GetCooldownForLevel(int32_t nLevel); // server.dll:0x2333b0 (123 B)

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecManaTriggerPercentage; // +0x590
    CUtlVector<float> m_vecSilenceDuration; // +0x5a8
    CUtlVector<int32_t> m_vecTargetCritMultiplier; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveCritPercent; // +0x5d8
    CUtlVector<float> m_vecDefensiveSilenceDuration; // +0x5f0
    CUtlVector<float> m_vecSupportCooldown; // +0x608
};
static_assert(offsetof(CDAC_Item_Bloodthorn, m_vecSupportCooldown) == 0x608, "CDAC_Item_Bloodthorn::m_vecSupportCooldown");
static_assert(sizeof(CDAC_Item_Bloodthorn) == 0x620, "CDAC_Item_Bloodthorn size");
