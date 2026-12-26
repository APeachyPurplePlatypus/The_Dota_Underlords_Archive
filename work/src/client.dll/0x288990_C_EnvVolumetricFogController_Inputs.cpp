// src: str "InputSetScattering" / "InputSetDrawDistance" / "InputSetAnisotropy"
// src: RTTI C_EnvVolumetricFogController; fields from schema (work/schemas/client.dll.json)
#include "include/c_env_volumetric_fog_inputs.h"

void C_EnvVolumetricFogController::InputSetScattering(CInputData& inputdata)
{
    m_flStartScatterTime = ReadClientCurTime();
    m_flStartScattering = m_flScattering;
    m_flScattering = inputdata.value.Float();
}

void C_EnvVolumetricFogController::InputSetDrawDistance(CInputData& inputdata)
{
    m_flStartDrawDistanceTime = ReadClientCurTime();
    m_flStartDrawDistance = m_flDrawDistance;
    m_flDrawDistance = inputdata.value.Float();
}

void C_EnvVolumetricFogController::InputSetAnisotropy(CInputData& inputdata)
{
    m_flStartAnisoTime = ReadClientCurTime();
    m_flStartAnisotropy = m_flAnisotropy;
    m_flAnisotropy = inputdata.value.Float();
}
