#pragma once
// src: RTTI (.?AVCDAC_Item_HeartOfTarrasque@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Item_HeartOfTarrasque 0x620 [0 fields], base CDAC_Item 0x578);
//      str ("health_bonus", "bonus_hp_regen", "bonus_damage_multiplier", "bonus_damage_divisor", "death_health_bonus", "death_health_aoe");
//      reads dac_item_dtors.h and server_entities.h read-only.
// Standalone Source 2 server CDAC_Item_HeartOfTarrasque header.

#include <stddef.h>
#include <stdint.h>

#include "dac_item_dtors.h"

class KeyValues;

void Server_HeartKVSetInt(KeyValues* pKV, const char* pszKey, int32_t nVal);  // src: server.dll:0xbe8010
void Server_HeartKVSetFloat(KeyValues* pKV, const char* pszKey, float flVal); // src: server.dll:0xbe7f40

// ---- CDAC_Item_HeartOfTarrasque (schema server.dll.json: sizeof 0x620, 0 fields, base CDAC_Item 0x578) ----
class CDAC_Item_HeartOfTarrasque : public CDAC_Item {
public:
    CDAC_Item_HeartOfTarrasque(); // server.dll:0x26e940
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x26db80; the lists are named after the keys that it loads
    void PopulateIntrinsicModifierKV(KeyValues* pKV); // server.dll:0x26def0 (611 B)

    CUtlVector<int32_t> m_vecHealthBonus; // +0x578
    CUtlVector<float> m_vecBonusHpRegen; // +0x590
    CUtlVector<int32_t> m_vecOffensiveBonusDamageMultiplier; // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveBonusDamageDivisor; // +0x5c0
    CUtlVector<float> m_vecDefensiveBonusHpRegen; // +0x5d8
    CUtlVector<int32_t> m_vecSupportHealthBonus; // +0x5f0
    CUtlVector<int32_t> m_vecSupportHealthAoe; // +0x608
};
static_assert(offsetof(CDAC_Item_HeartOfTarrasque, m_vecSupportHealthAoe) == 0x608, "CDAC_Item_HeartOfTarrasque::m_vecSupportHealthAoe");
static_assert(sizeof(CDAC_Item_HeartOfTarrasque) == 0x620, "CDAC_Item_HeartOfTarrasque size");
