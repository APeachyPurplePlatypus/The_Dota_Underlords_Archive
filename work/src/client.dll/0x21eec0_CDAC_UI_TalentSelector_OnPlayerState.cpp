// src: RTTI .?AVCDAC_UI_TalentSelector@@ (handler registered by the constructor client.dll:0x21dd40); str "HasUnselectedTalent"
#include "source2/client_panorama_swipe_talent_event_parsers.h"
#include "source2/client_ui_talent_selector.h"

extern PlayerSlot_t g_nClientLocalPlayerSlot; // src: client.dll:0x115a7d9 (client_panel_event_handlers.h declares the byte)

// client.dll:0x21eec0
bool CDAC_UI_TalentSelector::OnPublicPlayerStateUpdated(PlayerSlot_t playerSlot) {
    if (g_nClientLocalPlayerSlot.m_nSlot == playerSlot.m_nSlot) {
        m_pPanel->RemoveClass("HasUnselectedTalent");
        panorama::UIEngine()->DispatchEventAsync(0.5f, CreateUIEvent_DACTalentSelectorUpdate(this));
    }
    return true;
}
