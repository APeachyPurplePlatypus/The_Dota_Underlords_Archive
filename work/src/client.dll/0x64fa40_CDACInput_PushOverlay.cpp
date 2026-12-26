// src: RTTI (.?AVCDACInput@@, client_dac_input.h)
//      disasm (client.dll:0x64fa40, 304 B, 4-chunk CHAININFO)
//      guess - CDACInput::PushOverlay (adds overlay kind to m_vecOverlays if not already present)

#include "source2/client_dac_input.h"

void CDACInput_PushOverlay(CDACInput* pInput, int32_t nOverlay) {
    if (!pInput->m_vecOverlays.HasElement(nOverlay)) {
        pInput->m_vecOverlays.AddToTail(nOverlay);
    }
}
