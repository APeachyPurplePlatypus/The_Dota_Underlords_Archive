// src: RTTI .?AVCDACCameraManager@@, .?AVCDACCameraViewGame@@; str "dac_scroll_camera_up", "-dac_tilt_camera_modifier"
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_dac_camera_manager.h"
#include "source2/client_dac_input.h"
#include "source2/mathlib/vector_inlines.h"
#include <math.h>

class CCommandContext;
class CCommand;

const int k_nDACCameraViewGame = 1; // guess: name (the view with that index is cast to CDACCameraViewGame)
const int k_nDACCameraViewStart = 4; // guess: name (the constructor selects this view, the first update leaves it)

// client.dll:0x63b600
CDACCameraView* CDACCameraManager::SetCurrentView(int nView, float flBlendTime) {
    if (m_nCurrentView == nView)
        return GetView(m_nCurrentView);

    if (CDACCameraView* pOldView = GetView(m_nCurrentView)) {
        pOldView->OnExit();
        m_Blender.m_Params.SetFromCamera(GetActiveCamera());
        m_ViewTimer.Start(flBlendTime);
    }
    m_nCurrentView = nView;
    CDACCameraView* pNewView = GetView(m_nCurrentView);
    pNewView->OnEnter();
    return pNewView;
}

// client.dll:0x63b330
void CDACCameraManager::Update() {
    if (m_nCurrentView == k_nDACCameraViewStart)
        SetCurrentView(k_nDACCameraViewGame, 0.0f);

    if (GetActiveCamera()) {
        UpdateView();
        if (g_pDacInputRootHolder && g_pDacInputRootHolder->m_pPanel->GetRootPanel()->IsVisible())
            UpdateHudPanel(g_pDacInputRootHolder->m_pUnk128);
    }
    if (CBaseCamera* pCamera = GetActiveCamera()) {
        const Vector vecForward = pCamera->GetForward();
        m_vecTarget = pCamera->GetCameraPosition();
        m_flViewPitch = -atan2f(vecForward.z, sqrtf(vecForward.x * vecForward.x + vecForward.y * vecForward.y));
    }
    CBaseCameraManager::Update();
}

// client.dll:0x63c480
void ConCmd_dac_tilt_camera_modifier_end(const CCommandContext& ctx, const CCommand& args) {
    CDACCameraManager* pManager = GetDACCameraManager(-1);
    pManager->m_nTarget = -1;
    if (!pManager->m_bTracking) {
        CDACCameraViewGame* pView = dynamic_cast<CDACCameraViewGame*>(pManager->GetView(k_nDACCameraViewGame));
        if (pView) {
            pView->m_flZoomStart = pView->GetZoom();
            pView->m_flZoom = 0.5f;
        }
    }
    pManager->m_bTracking = false;
}
