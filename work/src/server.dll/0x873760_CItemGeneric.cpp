// src: RTTI (.?AVCItemGeneric@@, .?AVCItem@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_item_generic.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CItem and CItemGeneric methods (3 RVAs / 378 B); the first two stand in the vtable of CItem (slots 263, 265):
//   OnPickedUp (0x873760, 224 B), FirePlayerPickup (0x873cd0, 77 B),
//   FirePlayerPulled (0x873d20, 77 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_item_generic.h"

// server.dll:0x873760 (224 B)
void CItem::OnPickedUp(CBaseEntity* pPlayer, CBaseEntity* pActivator) {
    {
        m_OnPlayerTouch.FireOutput(pActivator, this);
    }
    m_pfnTouch = nullptr;
    CThinkContextHash hEmpty = {0u};
    Server_ItemSetThink(this, nullptr, 0.0f, hEmpty, nullptr);
    g_pItemGenericGameRules->PlayerGotItem(pPlayer, this);
    if (g_pItemGenericGameRules->ItemShouldRespawn(this) == 5) {
        EntSlot162();
    } else {
        Server_ItemRemoveEntity(g_pItemGenericRemoveMgr, this);
    }
}

// server.dll:0x873cd0 (77 B)
void CItem::FirePlayerPickup(CBaseEntity* pOther) {
    m_OnPlayerPickup.FireOutput(pOther, this);
}

// server.dll:0x873d20 (77 B)
void CItemGeneric::FirePlayerPulled(CBaseEntity* pOther) {
    m_OnPlayerPulled.FireOutput(pOther, this);
}
