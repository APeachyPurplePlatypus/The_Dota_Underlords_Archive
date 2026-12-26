#pragma once
// src: RTTI (.?AVCDAC_Ability_Enno_PoisonSpin@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Ability_Enno_PoisonSpin 0x598 [0 fields], base CDAC_Ability_Underlord 0x538);
//      disasm (server.dll:0x0cc9e0);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDAC_Ability_Enno_PoisonSpin game header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

// ---- CDAC_Ability_Enno_PoisonSpin (schema server.dll.json: sizeof 0x598, 0 fields, base CDAC_Ability_Underlord : CDAC_Ability) ----
class CDAC_Ability_Enno_PoisonSpin : public CDAC_Ability {
public:
    float GetEffectiveCooldown(int nLevel) override;     // slot 229, server.dll:0x0cc9e0 (69 B)

    // Lists read by Spawn (server.dll:0x381200) and named after the keys
    CUtlVector<int32_t> m_vecTargetCount; // +0x538
    CUtlVector<int32_t> m_vecRange;       // +0x550
    CUtlVector<int32_t> m_vecDamage;      // +0x568
    CUtlVector<int32_t> m_vecHealing;     // +0x580
};
static_assert(sizeof(CDAC_Ability_Enno_PoisonSpin) == 0x598, "CDAC_Ability_Enno_PoisonSpin size");
