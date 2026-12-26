// src: RTTI .?AVCDAC_UI_UnderlordStatus@@ (client.dll). Handlers registered by the constructor client.dll:0x22f1d0
// (event names from the symbol initialisers). Area game.
#include "../../include/source2/client_ui_underlord_status.h"

using namespace panorama;

// client.dll:0x22f750; event "DACUnderlordStatusShowTooltip"
bool CDAC_UI_UnderlordStatus::OnShowTooltip() {
    if (!dac_ui_input_mode.Get())
        return false;
    if (m_pPanel->AscendantHasClass("RightPlayer"))
        return false;
    UIEngine()->DispatchEventAsync(0.0f, CreateUIEvent_DACShowPlayerTooltip(m_pTooltipTarget, m_nPlayerSlot));
    return true;
}

// client.dll:0x22f7d0; event "DACUnderlordStatusHideTooltip"
bool CDAC_UI_UnderlordStatus::OnHideTooltip() {
    UIEngine()->DispatchEventAsync(0.0f, CreateUIEvent_DACHidePlayerTooltip(this));
    return true;
}

// client.dll:0x22f810; event "DACSelectedPlayerChanged". Leaf function without an unwind entry: the comparators cannot
// address it, so it has no row (43 bytes, compared by hand against the shipped bytes).
bool CDAC_UI_UnderlordStatus::OnSelectedPlayerChanged() {
    for (int i = 0; i < k_nTalentAbilities; i++)
        m_flTalentAlpha[i] = 1.0f;
    return true;
}
