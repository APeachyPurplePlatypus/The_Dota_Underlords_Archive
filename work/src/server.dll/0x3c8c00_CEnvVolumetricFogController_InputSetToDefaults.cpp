// src: RTTI CEnvVolumetricFogController; str "SetToDefaults" (datadesc table at server.dll:0x3c7330)
// Restores the default scattering / anisotropy / draw distance, each as a timed blend from the current value
// (same shape as the recorded InputSetScattering/DrawDistance/Anisotropy, 0x3c8ea0_CEnvVolumetricFogController_FloatInputs.cpp).
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w167_volumetric_fog_controller.h"

// server.dll:0x3c8c00
void CEnvVolumetricFogController::InputSetToDefaults(CEntityInputData& inputdata) {
    m_flStartScatterTime.Set(CurTime());
    m_flStartScattering.Set(m_flScattering.Get());
    m_flScattering.Set(m_flDefaultScattering);

    m_flStartAnisoTime.Set(CurTime());
    m_flStartAnisotropy.Set(m_flAnisotropy.Get());
    m_flAnisotropy.Set(m_flDefaultAnisotropy);

    m_flStartDrawDistanceTime.Set(CurTime());
    m_flStartDrawDistance.Set(m_flDrawDistance.Get());
    m_flDrawDistance.Set(m_flDefaultDrawDistance);
}
