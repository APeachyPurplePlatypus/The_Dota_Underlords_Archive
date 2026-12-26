// src: RTTI - C_PointClientUIHUD (client.dll:0x07d150, vtable 0xd07010 slot 9)
#include "../../include/source2/client_point_client_ui_hud.h"

static constexpr float CLIENT_THINK_NEVER = -1.0f;

// src: guess - inline C_BaseEntity::SetNextClientThink / SetContextThink wrapper that
// checks the think callback before forwarding to CClientThinkList::SetNextClientThink (client.dll:0x823c30).
static inline void ScheduleClientThink(
    C_BaseEntity* pEnt,
    float flNextThink,
    void (*pfnThink)() = &ClientUIHud_ClientThinkThunk)
{
    if (pfnThink) {
        g_ClientUIHudThinkList.SetNextClientThink(pEnt->GetEntityHandle(), 0, pfnThink, flNextThink);
    }
}

// src: guess - run base model post-data update and disable default HUD client thinking.
void C_PointClientUIHUD::OnPostDataChanged(int32_t nUpdateType)
{
    ClientUIHud_BaseOnPostDataChanged(this, nUpdateType);
    ScheduleClientThink(this, CLIENT_THINK_NEVER);
}
