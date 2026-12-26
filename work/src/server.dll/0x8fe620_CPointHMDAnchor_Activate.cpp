// src: RTTI - CPointHMDAnchor, server.dll:0x8fe620
#include "source2/server_point_hmd_anchor.h"
#include "source2/interfaces/igameeventsystem.h"

// src: guess - slot 9 activates the entity and subscribes to its anchor event.
void CPointHMDAnchor::Activate(int nActivateType)
{
    BaseEntityActivate(this, nActivateType);

    CUtlDelegate<void(const void*)> handler(this, &CPointHMDAnchor::OnAnchorEvent);
    g_pGameEventSystem->RegisterGameEventHandlerAbstract(nullptr, handler.GetAbstractDelegate(), g_pHMDAnchorEvent, 0);
}
