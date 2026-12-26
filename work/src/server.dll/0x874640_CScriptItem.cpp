// src: RTTI (.?AVCScriptItem@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_script_item.h);
//      reads server_item_generic.h & server_entities.h read-only.
// Reconstructed Source 2 server CScriptItem methods (2 RVAs / 161 B):
//   OnPlayerPickupScript (0x8745e0, 81 B), OnPickedUp (0x874640, 80 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_script_item.h"

// server.dll:0x8745e0 (81 B, IItemPickupInterface secondary-base thunk)
void CScriptItem::OnPlayerPickupScript(CBaseEntity* pActivator) {
    m_OnPlayerPickupScript.FireOutput(pActivator, this);
}

// server.dll:0x874640 (80 B)
void CScriptItem::OnPickedUp(CBaseEntity* pUnused, CBaseEntity* pActivator) {
    (void)pUnused;
    m_OnPlayerTouch.FireOutput(pActivator, this);
}
