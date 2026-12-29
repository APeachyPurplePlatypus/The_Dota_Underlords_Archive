// src: RTTI (.?AVCPanoramaWorldPanel@@, .?AVCBaseWorldPanel@@ in client.dll:0x07ad90, vtable slot 7, 414 B);
//      str ("vr_worldui_interact_touch_panels_enabled", "OwnerContext").
// Canonical Source 2 CPanoramaWorldPanel::OnPointerHover reconstruction.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/client_worldpanel.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/tier1/convar.h"

// client.dll:0x07ad90 (414 B)
void CPanoramaWorldPanel::OnPointerHover(int32_t nSlot) {
    GetButtonState(nSlot);

    ConVarRef vr_worldui_interact_touch_panels_enabled("vr_worldui_interact_touch_panels_enabled");
    if (!vr_worldui_interact_touch_panels_enabled.IsValid() || !vr_worldui_interact_touch_panels_enabled.GetBool()) {
        if (m_nOwnerSlot == -1) {
            m_bAutoOwner = true;
            m_nOwnerSlot = nSlot;
        }
    }

    m_pPanelRoot->UIPanel()->SetAttribute("OwnerContext", static_cast<uint32_t>(nSlot));

    WorldPanelButtonState_t& btnState = GetButtonState(nSlot);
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
    event.m_nMouseFlags = 0;
    event.m_nMouseWheel = 0;
    event.m_bMouseShift = false;
    event.m_nSource = 3;
    event.m_nCode = 10;
    event.m_nButtons = -1;
    event.m_flMouseX = static_cast<float>(static_cast<int>(static_cast<float>(m_pWindow->GetWidth()) * flX));
    event.m_flMouseY = static_cast<float>(static_cast<int>(static_cast<float>(m_pWindow->GetHeight()) * flY));

    m_pWindow->GetInputSink()->OnInputEvent(event, true);
}
