// src: RTTI .?AVCPointHMDAnchorOverride@@ slot 9: CPointHMDAnchor::Activate (0x8fe620) expanded, then the entity registers itself.
#include "source2/server_point_hmd_anchor.h"
#include "source2/entity_handle_parts.h"

// server.dll:0x8fef60 (150 B)
void CPointHMDAnchorOverride::Activate(int nActivateType) {
    BaseEntityActivate(this, nActivateType);
    g_pRotateAnchorEventSystem->RegisterListener(
        0,
        CUtlDelegate<void(void*)>(static_cast<CPointHMDAnchor*>(this), &CPointHMDAnchor::OnRotateAnchor),
        g_pRotateAnchorEvent,
        0);
    SetHandlePartsFromEntity(s_hOverride, this);
}
