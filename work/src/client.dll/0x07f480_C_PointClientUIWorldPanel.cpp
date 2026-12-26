// src: RTTI - C_PointClientUIWorldPanel (client.dll:0x07f480, vtable 0xd062d8 slot 227)
#include "include/client_point_world_panel_think.h"

static constexpr float CLIENT_THINK_NEVER = -1.0f;

// src: guess - inline C_BaseEntity::SetNextClientThink / SetContextThink wrapper that
// checks the think callback before forwarding to CClientThinkList::SetNextClientThink (client.dll:0x823c30).
static inline void ScheduleClientThink(
    C_BaseEntity* pEnt,
    float flNextThink,
    void (*pfnThink)() = &WorldPanel_ClientThinkThunk)
{
    if (pfnThink) {
        g_WorldPanelThinkList.SetNextClientThink(pEnt->GetEntityHandle(), 0, pfnThink, flNextThink);
    }
}

// src: guess - cancel default client thinking on a world panel entity (slot 227).
void C_PointClientUIWorldPanel::DisableClientThink()
{
    ScheduleClientThink(this, CLIENT_THINK_NEVER);
}
