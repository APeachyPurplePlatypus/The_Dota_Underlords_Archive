// src: RTTI .?AVCFuncElectrifiedVolume@@ slot 5.
#include "source2/server_func_electrified_volume.h"
#include "include/particle_system_precache.h"

void Server_BaseModelEntityPrecacheModel(CBaseModelEntity* pEntity, CEntityPrecacheContext* pContext, const char* pszDefaultModel, uint32_t nFlags); // src: server.dll:0x3abac0

inline void PrecacheOptionalEffect(const CUtlSymbolLarge& iszEffect, CEntityPrecacheContext* pContext) {
    if (iszEffect.m_pString)
        PrecacheParticleSystemResource(iszEffect.m_pString, pContext->m_pManifest);
}

// server.dll:0x895610 (392 B)
void CFuncElectrifiedVolume::Precache(CEntityPrecacheContext* pContext) {
    EntityInstance_Precache(this, pContext);
    Server_BaseModelEntityPrecacheModel(this, pContext, nullptr, 0);
    PrecacheOptionalEffect(m_EffectName, pContext);
    PrecacheOptionalEffect(m_EffectInterpenetrateName, pContext);
    PrecacheOptionalEffect(m_EffectZapName, pContext);
}
