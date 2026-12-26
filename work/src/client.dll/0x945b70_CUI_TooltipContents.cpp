// src: RTTI (.?AVCUI_TooltipContents@@ in client.dll:0x945b70)
// Reconstructed CUI_TooltipContents::BHasEventProperty.

#include "../../include/source2/client_ui_tooltip_contents.h"

bool CUI_TooltipContents::BHasEventProperty(panorama::CPanoramaSymbol symName) {
    static panorama::CPanoramaSymbol s_symOnTooltipLoaded("ontooltiploaded");
    static panorama::CPanoramaSymbol s_symOnShowTooltip("onshowtooltip");
    static panorama::CPanoramaSymbol s_symOnHideTooltip("onhidetooltip");

    if (symName.m_nId == s_symOnTooltipLoaded.m_nId ||
        symName.m_nId == s_symOnShowTooltip.m_nId ||
        symName.m_nId == s_symOnHideTooltip.m_nId) {
        return true;
    }
    return BHasEventPropertyBase(symName);
}
