#pragma once
// Inline helpers of the item notifications. src: expanded in client.dll:0x19c210, 0x19c5c0 (str "ItemIcon",
// "DAC_UI.Scoreboard_Opp_ItemTier1" / "...Tier2"). guess: every function name.
#include "dac_definitions.h"
#include "panorama_panel2d.h"

enum { MIN_NOTIFIED_TIER = 4 };

// The sound the notification plays when it is shown.
inline void SetItemSound(panorama::CPanel2D* pNotification, const DACItemDef& itemDef) {
    if (itemDef.m_nTier < MIN_NOTIFIED_TIER)
        pNotification->m_pPanel->SetAttribute("OnShowSound", "DAC_UI.Scoreboard_Opp_ItemTier1");
    else
        pNotification->m_pPanel->SetAttribute("OnShowSound", "DAC_UI.Scoreboard_Opp_ItemTier2");
}

inline panorama::CImagePanel* GetChildImage(panorama::CPanel2D* pPanel, const char* pszID) {
    panorama::IUIPanel* pChild = pPanel->m_pPanel->FindChildInLayoutFileRequired(pszID);
    return pChild ? static_cast<panorama::CImagePanel*>(pChild->ClientPtr()) : nullptr;
}

// Shows an image without a crop rectangle of its own.
inline void SetImageSource(panorama::CImagePanel* pImagePanel, const char* pszSource) {
    panorama::ImageSourceDesc_t image;
    image.m_bHasCropRect = pImagePanel->m_bPreserveAspect;
    pImagePanel->SetImageInternal(pszSource, nullptr, nullptr, image);
}
