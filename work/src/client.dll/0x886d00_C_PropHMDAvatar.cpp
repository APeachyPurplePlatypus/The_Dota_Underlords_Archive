// src: RTTI - C_PropHMDAvatar (client.dll:0x886d00, vtable 0xe986e8 slot 9)
#include "../../include/source2/client_prop_hmd_avatar.h"

static constexpr float CLIENT_THINK_ALWAYS = -1293.0f;

// src: guess - inline C_BaseEntity::SetNextClientThink / SetContextThink wrapper that
// checks the think callback before forwarding to CClientThinkList::SetNextClientThink (client.dll:0x823c30).
static inline void ScheduleClientThink(
    C_BaseEntity* pEnt,
    float flNextThink,
    void (*pfnThink)() = &HMDAvatar_ClientThinkThunk)
{
    if (pfnThink) {
        g_HMDAvatarThinkList.SetNextClientThink(pEnt->GetEntityHandle(), 0, pfnThink, flNextThink);
    }
}

// src: guess - run tracked-object post-data update, schedule continuous avatar thinking, and clear no-draw state.
void C_PropHMDAvatar::OnPostData(int32_t nUpdateType)
{
    HMDAvatar_BaseOnPostData(this, nUpdateType);
    ScheduleClientThink(this, CLIENT_THINK_ALWAYS);
    AddToEntityList(2, 0);
}
