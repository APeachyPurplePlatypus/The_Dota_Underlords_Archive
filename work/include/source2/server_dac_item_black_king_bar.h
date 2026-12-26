#pragma once
// src: RTTI (.?AVCDAC_Item_Black_King_Bar@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Item_Black_King_Bar 0x578 [0 fields], base CDAC_Item 0x578);
//      reads dac_item_dtors.h & server_abilities.h read-only.
// Standalone Source 2 server CDAC_Item_Black_King_Bar header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "dac_item_dtors.h"
#include "server_abilities.h"

// ---- CDAC_Item_Black_King_Bar (schema server.dll.json: sizeof 0x578, 0 fields, base frozen CDAC_Item 0x578) ----
class CDAC_Item_Black_King_Bar : public CDAC_Item {
public:
    DACAbilityID_t GetItemIDValue(); // guess: server.dll:0x0b6820 (27 B) non-virtual wrapper returning GetItemID() (slot 275) by value
};
static_assert(sizeof(CDAC_Item_Black_King_Bar) == 0x578, "CDAC_Item_Black_King_Bar size");
