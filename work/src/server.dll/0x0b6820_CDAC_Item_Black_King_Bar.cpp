// src: RTTI (.?AVCDAC_Item_Black_King_Bar@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Item_Black_King_Bar 0x578 [0 fields]);
//      reads server_abilities.h read-only.
// Reconstructed Source 2 server CDAC_Item_Black_King_Bar::GetItemIDValue
// (server.dll:0x0b6820, 27 B, exact-refs).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_dac_item_black_king_bar.h"

// server.dll:0x0b6820 (27 B, exact-refs)
DACAbilityID_t CDAC_Item_Black_King_Bar::GetItemIDValue() {
    return GetItemID();
}
