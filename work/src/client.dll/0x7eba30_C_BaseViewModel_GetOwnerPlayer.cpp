// src: RTTI .?AVC_BaseViewModel@@ (vtable client.dll:0xe65c38 slot 109 / +0x368;
//      calls C_BaseViewModel::GetOwnerEntity slot 266 / +0x850 and C_BaseEntity::IsPlayer slot 148 / +0x4a0);
//      declared C_BaseViewModel::GetOwnerPlayer in work/include/source2/client_entities.h;
//      ToBasePlayer helper in work/src/client.dll/include/w193_entity_lookup.h.
// Reconstructed Source 2 Translation Unit: client/c_baseviewmodel.cpp (GetOwnerPlayer).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"

// client.dll:0x7eba30 (56 B)
C_BasePlayer* C_BaseViewModel::GetOwnerPlayer() {
    return ToBasePlayer(GetOwnerEntity());
}
