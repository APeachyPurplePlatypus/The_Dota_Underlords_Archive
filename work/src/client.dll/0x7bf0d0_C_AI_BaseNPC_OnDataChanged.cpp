// src: RTTI - C_AI_BaseNPC (client.dll:0x7bf0d0, vtable 0xe64118 slot 86)
#include "../../include/source2/client_ai_basenpc.h"

static constexpr float CLIENT_THINK_ALWAYS = -1293.0f;

// src: guess - inline C_BaseEntity scene-object override flag setter (m_nSceneObjectOverrideFlags at +0x2e8).
static inline void SetSceneObjectOverrideFlag(C_BaseEntity* pEnt, uint8_t nFlag, bool bEnable)
{
    if (bEnable) {
        pEnt->m_nSceneObjectOverrideFlags |= nFlag;
    } else {
        pEnt->m_nSceneObjectOverrideFlags &= static_cast<int8_t>(~nFlag);
    }
}

// src: guess - inline C_BaseEntity::SetNextClientThink / SetContextThink wrapper that
// checks the think callback before forwarding to CClientThinkList::SetNextClientThink (client.dll:0x823c30).
static inline void ScheduleClientThink(
    C_BaseEntity* pEnt,
    float flNextThink,
    void (*pfnThink)() = &Npc_ClientThinkThunk)
{
    if (pfnThink) {
        g_NpcThinkList.SetNextClientThink(pEnt->GetEntityHandle(), 0, pfnThink, flNextThink);
    }
}

// src: guess - run base animating data update, enable scene-object override bit 0, and schedule continuous NPC thinking.
void C_AI_BaseNPC::OnDataChanged(int32_t nUpdateType)
{
    BaseAnimatingOnDataChanged(nUpdateType);
    SetSceneObjectOverrideFlag(this, 1, true);
    ScheduleClientThink(this, CLIENT_THINK_ALWAYS);
}
