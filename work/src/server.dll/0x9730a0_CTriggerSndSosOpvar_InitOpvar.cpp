// src: called by CTriggerSndSosOpvar::Spawn (server.dll:0x9732d0); the waiting part is the public Source SDK triggers.cpp
//      CTriggerMultiple::ActivateMultiTrigger, matched as server.dll:0x974020.
#define GAME_DLL
#include "source2/server_trigger_snd_sos_opvar.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"

// public Source SDK baseentity.cpp CBaseEntity::GetNextThink
static inline float GetNextThink(const CBaseEntity* pEntity) {
    if (pEntity->m_nNextThinkTick == TICK_NEVER_THINK)
        return TICK_NEVER_THINK;

    return gpGlobals->m_flTickInterval * pEntity->m_nNextThinkTick;
}

// server.dll:0x9730a0 (558 B)
void CTriggerSndSosOpvar::InitOpvar() {
    if (GetNextThink(this) > CurTime())
        return; // still waiting for reset time

    UpdateOpvar();

    if (m_flWait > 0) {
        Entity_SetThink(this, static_cast<BASEPTR>(&CTriggerSndSosOpvar::WaitOver), 0.0f, ThinkContextToken(), nullptr);
        Entity_SetNextThink(this, CurTime() + m_flWait, ThinkContextToken());
    } else {
        CollisionProp_DisableTouchEvents(&m_Collision);
        Entity_SetNextThink(this, CurTime() + 0.1f, ThinkContextToken());
        Entity_SetThink(this, &CBaseEntity::SUB_Remove, 0.0f, ThinkContextToken(), nullptr);
    }
}
