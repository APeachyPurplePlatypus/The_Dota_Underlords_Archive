#pragma once
// src: RTTI (.?AVCDAC_Item_ForceStaff@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Item_ForceStaff 0x618 [1 field], base CDAC_Item 0x578);
//      reads dac_ability_item_dtors.h, dac_item_dtors.h, and server_entities.h read-only.
// Standalone Source 2 server CDAC_Item_ForceStaff ops header (zero ODR with dac_ability_item_dtors.h).

#include <stddef.h>
#include <stdint.h>

#include "dac_ability_item_dtors.h"

// ---- CDAC_Item_ForceStaffOps (derives frozen CDAC_Item_ForceStaff sizeof 0x618 read-only) ----
class CDAC_Item_ForceStaffOps : public CDAC_Item_ForceStaff {
public:

    int32_t GetBonusPushDistance(); // server.dll:0x25f0e0 (94 B)
    float GetBonusPushDuration();   // server.dll:0x25f140 (99 B)
};
static_assert(sizeof(CDAC_Item_ForceStaffOps) == 0x618, "CDAC_Item_ForceStaffOps size");
