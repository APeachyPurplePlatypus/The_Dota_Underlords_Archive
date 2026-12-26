// src: RTTI of the classes, vtable slot 24 (panorama::CPanel2D::BIsClientPanelEvent); str in each function.
// Each class says which panel events it raises itself, so that a layout file may name a handler for them.
#include "source2/client_ui_popup.h"
#include "source2/client_ui_popup_manager.h"

// client.dll:0x93fa70 (160 B)
bool CUI_Popup::BIsClientPanelEvent(panorama::CPanoramaSymbol symEvent)
{
    static const panorama::CPanoramaSymbol onPopupDisplayed("onpopupdisplayed");
    if (symEvent == onPopupDisplayed)
        return true;

    return CPanel2D::BIsClientPanelEvent(symEvent);
}

// client.dll:0x942fc0 (160 B)
bool CUI_PopupManager::BIsClientPanelEvent(panorama::CPanoramaSymbol symEvent)
{
    static const panorama::CPanoramaSymbol onPopupsDismissed("onpopupsdismissed");
    if (symEvent == onPopupsDismissed)
        return true;

    return CPanel2D::BIsClientPanelEvent(symEvent);
}
