#pragma once
// src: RTTI (.?AVCDAC_Item_HornOfTheAlpha@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Item_HornOfTheAlpha 0x608 [0 fields], base CDAC_Item 0x578);
//      str ("summon_unit_id", "summon_range", "summon_cooldown", "summon_duration", "bonus_attack_count", "bonus_max_hp");
//      reads dac_item_dtors.h and server_entities.h read-only.
// Standalone Source 2 server CDAC_Item_HornOfTheAlpha header.

#include <stddef.h>
#include <stdint.h>

#include "dac_item_dtors.h"

class KeyValues;

void Server_HornKVSetInt(KeyValues* pKV, const char* pszKey, int32_t nVal);  // src: server.dll:0xbe8010
void Server_HornKVSetFloat(KeyValues* pKV, const char* pszKey, float flVal); // src: server.dll:0xbe7f40

// ---- CDAC_Item_HornOfTheAlpha (schema server.dll.json: sizeof 0x608, 0 fields, base CDAC_Item 0x578) ----
class CDAC_Item_HornOfTheAlpha : public CDAC_Item {
public:
    CDAC_Item_HornOfTheAlpha(); // server.dll:0x2714c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV); // server.dll:0x2704a0 (560 B)

    CUtlVectorRaw m_vecSpecial[6]; // +0x578..+0x608
};
static_assert(offsetof(CDAC_Item_HornOfTheAlpha, m_vecSpecial) == 0x578, "CDAC_Item_HornOfTheAlpha::m_vecSpecial");
static_assert(sizeof(CDAC_Item_HornOfTheAlpha) == 0x608, "CDAC_Item_HornOfTheAlpha size");
