// src: public Source SDK 2013 game/server/props.cpp CBreakableProp::CopyFadeFrom;
//      schema CBaseModelEntity::m_flFadeScale (+0x5a4), CBreakableProp::m_flDefaultFadeScale (+0x9b8),
//      CBaseEntity::m_aThinkFunctions (+0x180), CBaseEntity::m_nNextThinkTick (+0x258).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#include <stddef.h>
#include <stdint.h>

#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_entity_think.h"

// src: server.dll:0xfb6ee8 (CUtlStringToken hash 0x3f8c3595 for the fade-scale think context)
extern const ThinkContextToken g_FadeScaleThinkContext;

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseModelEntity, m_flFadeScale)

static inline float GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

static inline int GetIndexForThinkContext(CBaseEntity* pEnt, ThinkContextToken context) {
    for (int i = 0; i < pEnt->m_aThinkFunctions.m_Size; ++i) {
        thinkfunc_t* pElems = static_cast<thinkfunc_t*>(pEnt->m_aThinkFunctions.m_Memory.m_pMemory);
        if (context.m_nHashCode == pElems[i].m_nContext.m_nHashCode) {
            return i;
        }
    }
    return -1;
}

static inline float GetNextThink(CBaseEntity* pEnt, ThinkContextToken context) {
    if (context.m_nHashCode == 0) {
        if (pEnt->m_nNextThinkTick == TICK_NEVER_THINK) {
            return static_cast<float>(TICK_NEVER_THINK);
        }
        return pEnt->m_nNextThinkTick * gpGlobals->m_flTickInterval;
    }
    int idx = GetIndexForThinkContext(pEnt, context);
    if (idx == -1) {
        return static_cast<float>(TICK_NEVER_THINK);
    }
    thinkfunc_t* pElems = static_cast<thinkfunc_t*>(pEnt->m_aThinkFunctions.m_Memory.m_pMemory);
    int nTick = pElems[idx].m_nNextThinkTick;
    if (nTick == TICK_NEVER_THINK) {
        return static_cast<float>(TICK_NEVER_THINK);
    }
    return nTick * gpGlobals->m_flTickInterval;
}

// server.dll:0x70ca20 (441 B)
void CBreakableProp_CopyFadeFrom(CBreakableProp* pThis, CBreakableProp* pSource) {
    pThis->m_flDefaultFadeScale = pSource->m_flDefaultFadeScale;
    SetNetworkVar<CBaseModelEntity_NetworkVar_m_flFadeScale>(pThis->m_flFadeScale, pSource->GetFadeScale());
    if (pThis->GetFadeScale() != pThis->m_flDefaultFadeScale) {
        float flNextThink = GetNextThink(pSource, g_FadeScaleThinkContext);
        if (flNextThink < GetCurTime() + gpGlobals->m_flTickInterval) {
            flNextThink = GetCurTime() + gpGlobals->m_flTickInterval;
        }
        Entity_SetThink(pThis, static_cast<BASEPTR>(&CBreakableProp::RampToDefaultFadeScale),
                        flNextThink, g_FadeScaleThinkContext, nullptr);
    }
}
