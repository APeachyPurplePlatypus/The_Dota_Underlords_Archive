// src: event "DACEventDataUpdated" registered by the constructor client.dll:0x229520; str "UnderlordIsSelected"
#include "include/dac_event_definition.h"
#include "source2/client_panorama_panel_state_handlers.h"

// client.dll:0x22a1b0
bool CDAC_UI_UnderlordConfig::OnEventDataUpdated(EventID_t nEventID) {
    UnderlordID_t nSelected = CDACEventSchema::GetSchema(nEventID)->GetSelectedUnderlord();
    bool bIsSelected = nSelected.m_Value != 0 && m_nUnderlordID.m_Value == nSelected.m_Value;
    m_pPanel->SetHasClass("UnderlordIsSelected", bIsSelected);
    return true;
}
