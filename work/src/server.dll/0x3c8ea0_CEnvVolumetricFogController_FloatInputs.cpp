// src: RTTI CEnvVolumetricFogController; schema; str "InputSetScattering" "InputSetDrawDistance" "InputSetAnisotropy" (datadesc table at 0x3c7330)
// Input handlers that start a timed blend: record the start time and the current value, then set the new target.
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast (area recipe flags).
// guess: function names. The shared declaration has no Input* members, so these are file-local functions taking the entity;
// the networked fields are CNetworkVarBase wrappers (include/w145_netvar.h).
#include "include/w145_volfog.h"

static float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x3c8ea0 (269 B)
void CEnvVolumetricFogController_InputSetScattering(CEnvVolumetricFogController* pThis, const CEntityInputData& in) {
    pThis->m_flStartScatterTime.Set(!gpGlobals ? 0.0f : gpGlobals->GetCurTime());
    pThis->m_flStartScattering.Set(pThis->m_flScattering.Get());
    pThis->m_flScattering.Set(InputToFloat(in));
}

// server.dll:0x3c8fb0 (269 B)
void CEnvVolumetricFogController_InputSetDrawDistance(CEnvVolumetricFogController* pThis, const CEntityInputData& in) {
    pThis->m_flStartDrawDistanceTime.Set(!gpGlobals ? 0.0f : gpGlobals->GetCurTime());
    pThis->m_flStartDrawDistance.Set(pThis->m_flDrawDistance.Get());
    pThis->m_flDrawDistance.Set(InputToFloat(in));
}

// server.dll:0x3c90c0 (269 B)
void CEnvVolumetricFogController_InputSetAnisotropy(CEnvVolumetricFogController* pThis, const CEntityInputData& in) {
    pThis->m_flStartAnisoTime.Set(!gpGlobals ? 0.0f : gpGlobals->GetCurTime());
    pThis->m_flStartAnisotropy.Set(pThis->m_flAnisotropy.Get());
    pThis->m_flAnisotropy.Set(InputToFloat(in));
}
