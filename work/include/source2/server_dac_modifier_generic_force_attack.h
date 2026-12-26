#pragma once
// src: RTTI (.?AVCDAC_Modifier_Generic_ForceAttackTarget@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      reads server_dac_modifier_lc_duel_ally.h read-only.
// Standalone Source 2 server CDAC_Modifier_Generic_ForceAttackTarget header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_lc_duel_ally.h"

// ---- CDAC_Modifier_Generic_ForceAttackTarget (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Generic_ForceAttackTarget : public CDAC_Modifier {
public:
    void OnIntervalThink(); // server.dll:0x0f27a0 (124 B)
};
static_assert(sizeof(CDAC_Modifier_Generic_ForceAttackTarget) == 0x840, "size");
