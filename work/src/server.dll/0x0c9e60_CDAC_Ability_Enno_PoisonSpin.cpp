// src: RTTI (.?AVCDAC_Ability_Enno_PoisonSpin@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_ability_enno_poisonspin.h);
//      disasm (server.dll:0x0cc9e0);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Ability_Enno_PoisonSpin game method (1 RVA / 69 B):
//   GetEffectiveCooldown (0x0cc9e0, 69 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_ability_enno_poisonspin.h"

// server.dll:0x0cc9e0 (69 B)
float CDAC_Ability_Enno_PoisonSpin::GetEffectiveCooldown(int nLevel) {
    return GetCooldownMultiplier(nLevel) * GetAbilityCooldown(nLevel);
}
