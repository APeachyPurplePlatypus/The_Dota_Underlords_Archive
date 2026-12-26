// src: RTTI (.?AVCDAC_Ability_Wisp_Relocate@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_ability_wisp_relocate.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Ability_Wisp_Relocate method (1 RVA / 20 B):
//   CanCast (0x1535c0, 20 B).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include "../../include/source2/server_dac_ability_wisp_relocate.h"

// server.dll:0x1535c0 (20 B)
bool CDAC_Ability_Wisp_Relocate::CanCast() {
    return FindRelocatePartner() != nullptr;
}
