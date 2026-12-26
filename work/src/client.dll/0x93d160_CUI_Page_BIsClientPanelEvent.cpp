#include "source2/client_ui_page.h"

// src: RTTI CUI_Page vtable 0xd0fa48, slot 24 (panorama::CPanel2D::BIsClientPanelEvent).
bool CUI_Page::BIsClientPanelEvent(panorama::CPanoramaSymbol symEvent)
{
    static const panorama::CPanoramaSymbol onPageSetupSuccess("onpagesetupsuccess");
    static const panorama::CPanoramaSymbol onNavigatingTo("onnavigatingto");
    static const panorama::CPanoramaSymbol onNavigatedTo("onnavigatedto");
    static const panorama::CPanoramaSymbol onNavigatingAway("onnavigatingaway");
    static const panorama::CPanoramaSymbol onNavigatedAway("onnavigatedaway");

    if (symEvent == onPageSetupSuccess || symEvent == onNavigatingTo ||
        symEvent == onNavigatedTo || symEvent == onNavigatingAway ||
        symEvent == onNavigatedAway)
        return true;

    return CPanel2D::BIsClientPanelEvent(symEvent);
}
