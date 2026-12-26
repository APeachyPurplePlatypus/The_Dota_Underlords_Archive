// src: RTTI .?AVCPointClientUIWorldPanel@@ vtable slot 7. guess: name of the list of all world panels.
#include "source2/server_point_clientui_world_panel.h"
#include "source2/server_entity_handle_list.h"
#include "source2/tier1/utlvector.h"

extern CUtlVector<CHandle<CPointClientUIWorldPanel> > g_PointClientUIWorldPanels; // src: server.dll:0x126f010

// server.dll:0x09e800
void CPointClientUIWorldPanel::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseClientUIEntity::Spawn(pKeyValues);
    g_PointClientUIWorldPanels.AddToTail(CHandle<CPointClientUIWorldPanel>(HandleFromEntity(this)));
}
