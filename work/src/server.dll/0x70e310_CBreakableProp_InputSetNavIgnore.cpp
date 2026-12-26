// src: str "InputSetNavIgnore" / "SetNavIgnore" (CBreakableProp data description names this body); Source SDK
//      game/server/baseentity.h CBaseEntity::SetNavIgnore( float duration = FLT_MAX ) / ClearNavIgnore() (inline).
#include <float.h>
#include "../../include/source2/server_entities.h"

// The networked m_flNavIgnoreUntilTime store (the form of every networked float member: compare, notify, store).
inline void SetNavIgnoreUntilTime(CBaseEntity* pEntity, float flTime)
{
    if (pEntity->m_flNavIgnoreUntilTime != flTime) {
        pEntity->NetworkStateChanged(offsetof(CBaseEntity, m_flNavIgnoreUntilTime), -1, ChangeAccessorFieldPathIndex_t());
        pEntity->m_flNavIgnoreUntilTime = flTime;
    }
}

// src: Source SDK baseentity.h
inline void SetNavIgnore(CBaseEntity* pEntity, float duration = FLT_MAX)
{
    float flNavIgnoreUntilTime = (duration == FLT_MAX) ? FLT_MAX : gpGlobals->GetCurTime() + duration;
    if (flNavIgnoreUntilTime > pEntity->m_flNavIgnoreUntilTime) {
        SetNavIgnoreUntilTime(pEntity, flNavIgnoreUntilTime);
    }
}

// src: Source SDK baseentity.h
inline void ClearNavIgnore(CBaseEntity* pEntity)
{
    SetNavIgnoreUntilTime(pEntity, 0);
}

// server.dll:0x70e310 (128 B)
void CBreakableProp::InputSetNavIgnore(inputdata_t& inputdata)
{
    if (inputdata.value.m_bValue) {
        SetNavIgnore(this);
    } else {
        ClearNavIgnore(this);
    }
}
