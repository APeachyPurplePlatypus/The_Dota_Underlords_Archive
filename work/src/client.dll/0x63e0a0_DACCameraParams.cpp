// src: called by CDACCameraManager (client.dll:0x63b600, 0x63b330) and by the camera views (0x639c20, 0x63b8f0)
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_dac_camera_manager.h"
#include "source2/client_simple_camera.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/mathlib_vecmat.h"
#include <math.h>

void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // src: client.dll:0xad5b70

const float k_flDefaultZNear = 7.0f;            // guess: names
const float k_flDefaultZFar = 2500.0f;
const float k_flDefaultTargetDistance = 2000.0f; // for a camera that does not look down

// client.dll:0x63e0a0
void DACCameraParams::SetFromCamera(CBaseCamera* pCamera) {
    if (!pCamera)
        return;

    Vector vecOrigin = pCamera->GetCameraPosition();
    QAngle angView = pCamera->GetCameraAngles();
    Vector vecForward;
    AngleVectors(angView, &vecForward, nullptr, nullptr);
    float flDistance = vecForward.z < -0.0001f ? fabsf(vecOrigin.z / vecForward.z) : k_flDefaultTargetDistance;

    m_vecOrigin = vecOrigin;
    m_vecTarget = vecOrigin + vecForward * flDistance;
    m_flFOV = pCamera->GetFOV();
    m_flZNear = pCamera->GetZNear(k_flDefaultZNear);
    m_flZFar = pCamera->GetZFar(k_flDefaultZFar);
    m_bUnknown1c = pCamera->GetUnknown70();
    m_flDofNearBlurry = pCamera->GetDofNearBlurry();
    m_flDofNearCrisp = pCamera->GetDofNearCrisp();
    m_flDofFarCrisp = pCamera->GetDofFarCrisp();
    m_flDofFarBlurry = pCamera->GetDofFarBlurry();
    m_flDofTiltToGround = pCamera->GetDofTiltToGround();
    m_flUnknown3c = pCamera->GetUnknown74();
    m_flUnknown40 = pCamera->GetUnknown78();
}

// client.dll:0x63e260
void ApplyDACCameraParams(CSimpleCamera* pCamera, const DACCameraParams& params) {
    if (!pCamera)
        return;

    Vector vecOrigin = params.m_vecOrigin;
    QAngle angView;
    VectorAngles(params.m_vecTarget - vecOrigin, angView);
    pCamera->m_vecOrigin = vecOrigin;
    pCamera->m_angAngles = angView;
    pCamera->m_flFOV = params.m_flFOV;
    pCamera->m_flZNear = params.m_flZNear;
    pCamera->m_flZFar = params.m_flZFar;
    pCamera->SetUnknown70(params.m_bUnknown1c);
    pCamera->SetDofRange(params.m_flDofNearBlurry, params.m_flDofNearCrisp, params.m_flDofFarCrisp, params.m_flDofFarBlurry);
    pCamera->SetDofTiltToGround(params.m_flDofTiltToGround);
    pCamera->SetUnknown74(params.m_flUnknown3c);
    pCamera->SetUnknown78(params.m_flUnknown40);
}
