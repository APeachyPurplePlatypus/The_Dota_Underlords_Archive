// src: RTTI - C_EnvClock (client.dll:0x264700, vtable 0xd5eb98 slot 86)
#include "../../include/source2/client_env_clock.h"

static constexpr float CLIENT_THINK_ALWAYS = -1293.0f;

// src: guess - inline C_BaseEntity::SetNextClientThink / SetContextThink wrapper that
// checks the think callback before forwarding to CClientThinkList::SetNextClientThink (client.dll:0x823c30).
static inline void ScheduleClientThink(
    C_BaseEntity* pEnt,
    float flNextThink,
    void (*pfnThink)() = &EnvClock_ClientThinkThunk)
{
    if (pfnThink) {
        g_EnvClockThinkList.SetNextClientThink(pEnt->GetEntityHandle(), 0, pfnThink, flNextThink);
    }
}

// src: guess - forward base entity data change handling and schedule continuous clock thinking.
void C_EnvClock::OnDataChanged(int32_t nUpdateType)
{
    EnvClock_BaseOnDataChanged(this, nUpdateType);
    ScheduleClientThink(this, CLIENT_THINK_ALWAYS);
}
