// src: RTTI (.?AVCPanoramaWorldPanel@@, .?AVCBaseWorldPanel@@ in client.dll:0x07af30 vtable slot 8, 815 B;
//            client.dll:0x07b260 DispatchButton, 349 B);
//      str ("VRTouchApproachStop", event type 0x10a8268, factory 0x077740).
// Canonical Source 2 CPanoramaWorldPanel::OnPointerUnhover + DispatchButton reconstruction.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/client_worldpanel.h"
#include "source2/client_panorama_uievent_factories.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

struct VRTouchApproachStop {
    static panorama::CPanoramaSymbol s_symEvent; // src: client.dll:0x10a8268
};

static inline panorama::CPanelPtr<panorama::CPanel2D> MakeWorldPanelPtr(panorama::IUIPanel* pPanel) {
    panorama::CPanelPtr<panorama::CPanel2D> h;
    h.m_Handle = panorama::UIEngine()->GetPanelHandle(pPanel);
    return h;
}

// client.dll:0x07af30 (815 B)
void CPanoramaWorldPanel::OnPointerUnhover(int32_t nSlot) {
    WorldPanelButtonState_t& state = GetButtonState(nSlot);
    if (state.m_bWasDown) {
        state.m_bWasDown = false;
        DispatchButton(nSlot, 5, 0);
    }
    if (state.m_bHandled) {
        state.m_bHandled = false;
        DispatchButton(nSlot, 5, 1);
    }

    WorldPanelPointerState_t& ptrState = GetPointerState(nSlot);
    panorama::IUIPanel* pTouchPanel = ptrState.m_pTouchPanel;
    ptrState.m_pField00 = nullptr;
    ptrState.m_pField08 = nullptr;
    if (pTouchPanel != nullptr) {
        panorama::CPanel2D* pRoot = m_pPanelRoot;
        if (panorama::UIEngine()->AnyHandlerRegisteredForEvent(VRTouchApproachStop::s_symEvent)) {
            panorama::IUIEngine* pEngine = panorama::UIEngine();
            pEngine->DispatchEvent(CreateUIEvent_VRTouchApproachStop(
                pRoot, static_cast<uint32_t>(nSlot), MakeWorldPanelPtr(pTouchPanel)));
        }
    }
    ptrState.m_pTouchPanel = nullptr;

    if (m_bAutoOwner) {
        m_bAutoOwner = false;
        m_nOwnerSlot = -1;
    }

    DispatchButton(nSlot, 11, -1);
    state.m_nCount = 0;
}

// client.dll:0x07b260 (349 B)
void CPanoramaWorldPanel::DispatchButton(int32_t nSlot, int32_t nCode, int32_t nButton) {
    WorldPanelButtonState_t& btnState = GetButtonState(nSlot);
    if (nCode == 4 || nCode == 5) {
        bool bDown = (nCode == 4);
        if (nButton == 0) {
            btnState.m_bWasDown = bDown;
        } else if (nButton == 1) {
            btnState.m_bHandled = bDown;
        }
    }

    float flX = btnState.m_vecPosition.x;
    float flY = btnState.m_vecPosition.y;

    WorldPanelPointerState_t& ptrState = GetPointerState(nSlot);
    if (ptrState.m_pCapture != nullptr) {
        flX = ptrState.m_vecCapturePosition.x;
        flY = ptrState.m_vecCapturePosition.y;
        if (!btnState.m_bWasDown) {
            ptrState.m_pCapture = nullptr;
            ptrState.m_vecCapturePosition = g_vecInvalidPanelPosition;
        }
    }

    WorldPanelPointerEvent_t event;
    event.m_nSource = 3;
    event.m_nCode = nCode;
    event.m_nButtons = nButton;
    event.m_nMouseFlags = 0;
    event.m_nMouseWheel = 0;
    event.m_bMouseShift = false;
    event.m_flMouseX = static_cast<float>(static_cast<int>(static_cast<float>(m_pWindow->GetWidth()) * flX));
    event.m_flMouseY = static_cast<float>(static_cast<int>(static_cast<float>(m_pWindow->GetHeight()) * flY));

    m_pWindow->GetInputSink()->OnInputEvent(event, true);
}
