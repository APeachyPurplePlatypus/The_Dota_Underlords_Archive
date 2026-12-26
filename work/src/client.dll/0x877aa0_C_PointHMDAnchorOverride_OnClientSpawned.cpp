// src: RTTI .?AVC_PointHMDAnchorOverride@@ (vtable client.dll:0xe909e8 slot 9 -> client.dll:0x877aa0, 98 B);
//      mirrors server.dll:0x8fef60 (CPointHMDAnchorOverride::Activate) storing this entity's handle in s_hOverride.
// Canonical recipe: game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).
#include "source2/client_point_hmd_anchor.h"
#include "source2/entity_handle_parts.h"

// client.dll:0x877aa0 (98 B)
void C_PointHMDAnchorOverride::OnClientSpawned() {
    PointHMDAnchor_BaseEntityOnSpawned(this);
    SetHandlePartsFromEntity(s_hOverride, this);
}
