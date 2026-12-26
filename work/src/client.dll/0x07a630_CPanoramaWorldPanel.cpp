// src: RTTI (.?AVCPanoramaWorldPanel@@, .?AVCBaseWorldPanel@@ in client.dll)
// Reconstructed Source 2 CPanoramaWorldPanel methods (5 RVAs in client.dll):
//   CPanoramaWorldPanel::OnButtonEventA (0x07a630, 102 B),
//   CPanoramaWorldPanel::OnButtonEventB (0x07a6a0, 102 B),
//   CPanoramaWorldPanel::OnPointerEvent (0x07b3c0, 232 B; vtable slot 9),
//   CPanoramaWorldPanel::GetPointerState (0x07ba50, 306 B), InitSlotState (0x07bb90, 162 B; vtable slot 16).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_worldpanel.h"

// client.dll:0x07a630 (102 B)
void CPanoramaWorldPanel::OnButtonEventA(int32_t nSlot, int32_t nState) {
    bool* pReady = GetWorldPanelReadyFlag();
    if (m_bActive && *pReady && !m_bDisabled && (m_nOwnerSlot == -1 || m_nOwnerSlot == nSlot)) {
        DispatchButton(nSlot, 4, nState == 1);
    }
}

// client.dll:0x07a6a0 (102 B)
void CPanoramaWorldPanel::OnButtonEventB(int32_t nSlot, int32_t nState) {
    bool* pReady = GetWorldPanelReadyFlag();
    if (m_bActive && *pReady && !m_bDisabled && (m_nOwnerSlot == -1 || m_nOwnerSlot == nSlot)) {
        DispatchButton(nSlot, 5, nState == 1);
    }
}

// client.dll:0x07b3c0 (232 B)
void CPanoramaWorldPanel::OnPointerEvent(int32_t nSlot, int32_t nButtons, bool bTouched, float flValue,
                                         const WorldPanelVec2_t& vecPosition, float flUnused, const WorldPanelVec2_t& vecDelta) {
    bool* pReady = GetWorldPanelReadyFlag();
    if (m_bActive && *pReady && !m_bDisabled && (m_nOwnerSlot == -1 || m_nOwnerSlot == nSlot)) {
        WorldPanelPointerEvent_t event;
        event.m_nSource = 3;
        event.m_bAnalog = true;
        event.m_flValue = flValue;
        event.m_vecPosition = vecPosition;
        event.m_vecDelta = vecDelta;
        event.m_nCode = 15;
        event.m_bTouched = bTouched;
        event.m_nButtons = nButtons;
        m_pWindow->GetInputSink()->OnInputEvent(event, true);
    }
}

// client.dll:0x07ba50 (306 B)
WorldPanelPointerState_t& CPanoramaWorldPanel::GetPointerState(int32_t nSlot) {
    int nIndex = m_PointerStates.FindKey(nSlot);
    if (nIndex == m_PointerStates.InvalidIndex()) {
        InitSlotState(nSlot);
        nIndex = m_PointerStates.FindKey(nSlot);
    }
    return m_PointerStates[nIndex];
}

// client.dll:0x07bb90 (162 B)
void CPanoramaWorldPanel::InitSlotState(int32_t nSlot) {
    WorldPanelMapInsertKey(m_ButtonStates, nSlot);
    WorldPanelMapInsertKey(m_PointerStates, nSlot);
}
