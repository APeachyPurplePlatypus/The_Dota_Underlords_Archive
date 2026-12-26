// src: RTTI - CClient_Precipitation (client.dll:0x8bdad0, vtable 0xea6648 slot 9)
#include "../../include/source2/client_precipitation.h"

static constexpr float CLIENT_THINK_ALWAYS = -1293.0f;

// src: guess - inline C_BaseEntity::SetNextClientThink / SetContextThink wrapper that
// checks the think callback before forwarding to CClientThinkList::SetNextClientThink (client.dll:0x823c30).
static inline void ScheduleClientThink(
    C_BaseEntity* pEnt,
    float flNextThink,
    void (*pfnThink)() = &Precipitation_ClientThinkThunk)
{
    if (pfnThink) {
        g_PrecipitationThinkList.SetNextClientThink(pEnt->GetEntityHandle(), 0, pfnThink, flNextThink);
    }
}

// src: guess - schedule precipitation thinking after the base model update.
void CClient_Precipitation::OnPostData(int32_t nUpdateType)
{
    Precipitation_BaseOnPostData(this, nUpdateType);
    ScheduleClientThink(this, CLIENT_THINK_ALWAYS);
}
