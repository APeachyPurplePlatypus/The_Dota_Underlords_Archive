// src: public Source SDK game/server/triggers.cpp CTriggerMultiple::ActivateMultiTrigger; called by MultiTouch (server.dll:0x973fe0).
// Matches only as a link: work/notes/link-keeps-stores-of-expanded-locals.md.
#include "source2/server_trigger_multiple.h"
#include "source2/entity_handle_set.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_think.h"

// public Source SDK baseentity.cpp CBaseEntity::GetNextThink
static inline float GetNextThink(const CBaseEntity* pEntity) {
    if (pEntity->m_nNextThinkTick == TICK_NEVER_THINK)
        return TICK_NEVER_THINK;

    return gpGlobals->m_flTickInterval * pEntity->m_nNextThinkTick;
}

// the trigger was just touched/killed/used
// self.enemy should be set to the activator so it can be held through a delay
// so wait for the delay time before firing
// server.dll:0x974020 (600 B)
void CTriggerMultiple::ActivateMultiTrigger(CBaseEntity* pActivator) {
    if (GetNextThink(this) > CurTime())
        return; // still waiting for reset time

    SetHandleFromEntity(m_hActivator, pActivator);

    m_OnTrigger.FireOutput(EntityInstanceFromHandle(g_pEntityList, m_hActivator), this);

    if (m_flWait > 0) {
        Entity_SetThink(this, static_cast<BASEPTR>(&CTriggerMultiple::MultiWaitOver), 0.0f, ThinkContextToken(), nullptr);
        Entity_SetNextThink(this, CurTime() + m_flWait, ThinkContextToken());
    } else {
        // we can't just remove (self) here, because this is a touch function
        // called while C code is looping through area links...
        m_pfnTouch = nullptr;
        Entity_SetNextThink(this, CurTime() + 0.1f, ThinkContextToken());
        Entity_SetThink(this, &CBaseEntity::SUB_Remove, 0.0f, ThinkContextToken(), nullptr);
    }
}
