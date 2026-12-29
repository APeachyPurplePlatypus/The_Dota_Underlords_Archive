// src: RTTI (.?AVCBaseCameraManager@@, vtable client.dll:0xe834b0 slot 2; .?AVCNoClipCamera@@, .?AVCBaseCamera@@)
//      public Source SDK mathlib SimpleSpline / SimpleSplineRemapValClamped.
#define SOURCE2_NO_GLOBAL_NEW
#include <typeinfo>

#include "source2/client_entities.h"
#include "source2/client_base_entity_ops.h"
#include "source2/client_dac_camera_manager.h"
#include "source2/client_noclip_camera.h"
#include "source2/interfaces/ivengineclient2.h"

static inline float SimpleSpline(float value) {
    float valueSquared = value * value;
    return (3.0f * valueSquared - 2.0f * valueSquared * value);
}

static inline float SimpleSplineRemapValClamped(float val, float A, float B, float C, float D) {
    if (A == B)
        return val >= B ? D : C;
    float cVal = (val - A) / (B - A);
    if (cVal < 0.0f) cVal = 0.0f;
    if (cVal > 1.0f) cVal = 1.0f;
    return C + SimpleSpline(cVal) * (D - C);
}

// client.dll:0x816ed0 (548 B, slot 2)
void CBaseCameraManager::Update() {
    if (!g_pEngineClient->IsConnectedToServer())
        return;

    C_BasePlayer* pLocalPlayer = g_pLocalPlayer;
    if (pLocalPlayer) {
        uint8_t nMoveType = pLocalPlayer->m_MoveType;
        bool bIsNoClipCamera = (m_pActiveCamera && typeid(*m_pActiveCamera) == typeid(CNoClipCamera));
        if (nMoveType == 8) {
            if (!bIsNoClipCamera) {
                CNoClipCamera* pNoClip = dynamic_cast<CNoClipCamera*>(CreateCameraOfType(4));
                if (!pNoClip->Init()) {
                    delete pNoClip;
                } else {
                    SetCamera(pNoClip);
                }
            }
        } else if (bIsNoClipCamera) {
            ResetToDefaultCamera();
        }
    }

    if (!m_pActiveCamera)
        return;

    if (m_bTransitioning) {
        if (GetCurrentTime() >= m_flTransitionStartTime + m_flTransitionDuration) {
            m_bTransitioning = false;
            if (!IsDefaultCamera(m_pPreviousCamera)) {
                delete m_pPreviousCamera;
            }
            m_pPreviousCamera = nullptr;
        } else {
            m_flTransitionFraction = SimpleSplineRemapValClamped(
                GetCurrentTime(),
                m_flTransitionStartTime,
                m_flTransitionStartTime + m_flTransitionDuration,
                0.0f,
                1.0f);
            if (m_pPreviousCamera)
                m_pPreviousCamera->PreUpdate();
            if (m_pPreviousCamera)
                m_pPreviousCamera->Update();
            if (m_pPreviousCamera)
                m_pPreviousCamera->Deactivate();
        }
    }

    if (m_pActiveCamera)
        m_pActiveCamera->PreUpdate();
    if (m_pActiveCamera)
        m_pActiveCamera->Update();
    if (m_pActiveCamera)
        m_pActiveCamera->Deactivate();
}
