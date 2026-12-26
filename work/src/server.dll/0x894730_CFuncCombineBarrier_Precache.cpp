// src: RTTI .?AVCFuncCombineBarrier@@ slot 5; the effect names of its data description (0x893b00).
#include "source2/server_func_brush.h"
#include "include/particle_system_precache.h"

void Server_BaseModelEntityPrecacheModel(CBaseModelEntity* pEntity, CEntityPrecacheContext* pContext, const char* pszDefaultModel, uint32_t nFlags); // src: server.dll:0x3abac0

inline void PrecacheOptionalEffect(const CUtlSymbolLarge& iszEffect, CEntityPrecacheContext* pContext) {
    if (iszEffect.m_pString)
        PrecacheParticleSystemResource(iszEffect.m_pString, pContext->m_pManifest);
}

// server.dll:0x894730 (289 B)
void CFuncCombineBarrier::Precache(CEntityPrecacheContext* pContext) {
    EntityInstance_Precache(this, pContext);
    Server_BaseModelEntityPrecacheModel(this, pContext, nullptr, 0);
    PrecacheOptionalEffect(m_EffectName, pContext);
    PrecacheOptionalEffect(m_EffectInterpenetrateName, pContext);
}
