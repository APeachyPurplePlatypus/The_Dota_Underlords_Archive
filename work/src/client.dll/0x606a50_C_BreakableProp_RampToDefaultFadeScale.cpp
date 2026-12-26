// src: RTTI (.?AVC_BreakableProp@@); datadesc (server.dll:0x70a640 CBreakableProp::RampToDefaultFadeScale,
//      client.dll:0x603c10 C_BreakableProp); schema (C_BaseModelEntity::m_flFadeScale +0x644,
//      C_BreakableProp::m_flDefaultFadeScale +0x9d0); public Source SDK game/server/props.cpp.
#include "source2/client_props.h"

struct CThinkContextToken {
    uint32_t m_nHashCode;
};

// src: client.dll:0x25ba60 (C_BaseEntity::SetContextThink)
extern void Entity_SetContextThink(
    C_BaseEntity* pSelf,
    void (*pfnThink)(C_BreakableProp*),
    float flNextThink,
    CThinkContextToken context,
    void* pExtra);

// src: client.dll:0xecfba0 (0x3f8c3595, RampToDefaultFadeScale think context token)
extern const CThinkContextToken s_RampToDefaultFadeScaleContext;

static inline void SetFadeScale(C_BaseModelEntity* pEnt, float flScale) {
    if (pEnt->m_flFadeScale != flScale) {
        pEnt->m_flFadeScale = flScale;
    }
}

// client.dll:0x606a50 (287 B)
// src: datadesc (CBreakableProp::RampToDefaultFadeScale)
void C_BreakableProp_RampToDefaultFadeScale(C_BreakableProp* pProp) {
    float flNewFadeScale = pProp->GetFadeScaleVal() + (g_pClientGlobalVars->m_flTickInterval * pProp->m_flDefaultFadeScale * 0.5f);
    SetFadeScale(pProp, flNewFadeScale);

    if (pProp->GetFadeScaleVal() >= pProp->m_flDefaultFadeScale) {
        SetFadeScale(pProp, pProp->m_flDefaultFadeScale);
        Entity_SetContextThink(pProp, nullptr, ReadClientCurTime(), s_RampToDefaultFadeScaleContext, nullptr);
    } else {
        Entity_SetContextThink(
            pProp,
            &C_BreakableProp_RampToDefaultFadeScale,
            ReadClientCurTime() + g_pClientGlobalVars->m_flTickInterval,
            s_RampToDefaultFadeScaleContext,
            nullptr);
    }
}
