// src: RTTI (.?AVCEnvVolumetricFogController@@), schema (work/schemas/server.dll.json). The constructor brings the vtable and with it the
//      deleting destructor: server.dll:0x3c83f0 (621 B), 0x3c8660 (164 B).
#include "source2/server_env_volumetric_fog_controller.h"

inline float CurTime() // guess: name
{
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

CEnvVolumetricFogController::CEnvVolumetricFogController()
    : m_flFadeSpeed(0.0f)
    , m_flFadeInStart(0.0f)
    , m_flFadeInEnd(0.0f)
    , m_flIndirectStrength(0.0f)
    , m_nIndirectTextureDimX(0)
    , m_nIndirectTextureDimY(0)
    , m_nIndirectTextureDimZ(0)
    , m_bStartDisabled(false)
    , m_bEnableIndirect(false)
    , m_bIsMaster(false)
    , m_nForceRefreshCount(0)
{
    m_bActive = true;
    m_flStartAnisoTime = CurTime();
    m_flStartScatterTime = CurTime();
    m_flStartDrawDistanceTime = CurTime();
    m_flStartScattering = CurTime();
    m_bFirstTime = true;
}
