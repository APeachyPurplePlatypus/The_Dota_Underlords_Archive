// src: RTTI (.?AVCDAC_UI_Hud@@ in client.dll, ctor 0x14e700, handler registered at 0x14f3c4)
//      event "DACStartDraggingUnit" (0x10a8bec), str ("DAC_UI.Arena_HoldUnit_lp", "DraggingUnit")
//      client.dll:0x157eb0 (117 B)

#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_dac_input.h"
#include "source2/interfaces/isoundopsystem.h"

extern void CDACInput_UpdateDragVisuals(CDACInput* pInput); // src: client.dll:0x65bb40; guess: name

static uint32_t StartClientSoundEvent(const char* pszEventName) {
    if (!g_pSoundOpSystem)
        return 0;
    uint32_t nGuid;
    g_pSoundOpSystem->StartSoundEvent(&nGuid, pszEventName);
    return nGuid;
}

// src: str - event "DACStartDraggingUnit" handler on CDAC_UI_Hud (client.dll:0x157eb0)
bool CDAC_UI_Hud_OnStartDraggingUnit(CDAC_UI_Hud* pHud) {
    reinterpret_cast<uint32_t&>(pHud->m_Opaque1b8[4]) = StartClientSoundEvent("DAC_UI.Arena_HoldUnit_lp");
    pHud->m_pPanel->AddClass("DraggingUnit");
    CDACInput_UpdateDragVisuals(&g_DACInput);
    return true;
}
