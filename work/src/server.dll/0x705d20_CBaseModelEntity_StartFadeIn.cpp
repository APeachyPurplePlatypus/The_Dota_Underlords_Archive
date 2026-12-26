// src: guess - CBaseModelEntity fade-in starter (schedules think 0x705e30 with context token 0x7574958c;
//      paired with matched 0x706050 CBaseModelEntity::FUN_00706050).
//      schema CBaseEntity::m_fEffects (+0x320), CBaseModelEntity::m_flShadowStrength (+0x5a8),
//      CBaseEntity::SetEffects (vtable slot 196, +0x620).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#include <stddef.h>
#include <stdint.h>

#include "source2/networkvar_plain_member.h"
#include "source2/server_entity_think.h"

NETWORK_VAR_CHANGER(CBaseModelEntity, m_flShadowStrength)

// src: server.dll:0x3a5850 (CBaseEntity::SetContextThink; takes think callback pointer, time, token, extra)
extern void Entity_SetContextThinkFn(
    CBaseEntity* pSelf,
    void (*pfnThink)(CBaseModelEntity*),
    float flNextThink,
    uint32_t nContextToken,
    void* pExtra);

// src: server.dll:0x705e30 (paired fade-in think function)
extern void CBaseModelEntity_FadeInThink(CBaseModelEntity* pSelf);

static inline float GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

// server.dll:0x705d20 (270 B)
// src: guess - starts fading a model entity in via m_flShadowStrength and schedules fade-in think 0x705e30
void CBaseModelEntity_StartFadeIn(CBaseModelEntity* pSelf, float flDelay) {
    if (static_cast<bool>((pSelf->m_fEffects >> 4) & 1u)) {
        SetNetworkVar<CBaseModelEntity_NetworkVar_m_flShadowStrength>(pSelf->m_flShadowStrength, 0.0f);
        pSelf->SetEffects(pSelf->m_fEffects & ~0x10);
    }
    if (pSelf->m_flShadowStrength <= -1.0f) {
        SetNetworkVar<CBaseModelEntity_NetworkVar_m_flShadowStrength>(pSelf->m_flShadowStrength, 0.0f);
    }
    Entity_SetContextThinkFn(pSelf, &CBaseModelEntity_FadeInThink, GetCurTime() + flDelay, 0x7574958cu, nullptr);
}
