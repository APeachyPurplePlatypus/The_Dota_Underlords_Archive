// src: RTTI CDAC_UI_HudPlayerIcons, events "DACResolutionChanged" and "DACForceMobileLayoutChanged" registered at client.dll:0x162bc0
#include "source2/client_ui_main.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/panorama_fillcolor_p17.h"

extern int32_t g_nClientOverlayPhase; // src: client.dll:0x115a360, client_ui_format_and_callback_ops.h

namespace panorama {
const CUILength& ZeroPixels(); // src: guess - client.dll:0xb63a60 returns {0.0f, 1} at 0x104ce30
}

// client.dll:0x164030
bool CDAC_UI_HudPlayerIcons::OnResolutionChanged() {
    using panorama::ZeroPixels;
    auto* pWidthWindow = m_pPanel->GetParentWindow();
    auto* pHeightWindow = m_pPanel->GetParentWindow();
    const float flWidth = static_cast<float>(pWidthWindow->GetWindowWidth());
    const float flHeight = static_cast<float>(pHeightWindow->GetWindowHeight());
    const auto* pMain = g_pDACUIMain;
    m_flAspectWide = flWidth / flHeight;

    const bool bShowAllTabs = !pMain->m_bCondensedLayout;
    if (m_pPanel->HasClass("ShowAllTabs") != bShowAllTabs) {
        m_pSynergiesSection->SetPosition(ZeroPixels(), ZeroPixels(), ZeroPixels(), false);
        m_pItemsSection->SetPosition(ZeroPixels(), ZeroPixels(), ZeroPixels(), false);
        m_pBattleStatsSection->SetPosition(ZeroPixels(), ZeroPixels(), ZeroPixels(), false);
    }

    m_pPanel->SetHasClass("ShowAllTabs", bShowAllTabs);
    m_pPanel->SetHasClass("ShowOnlyOneTab", !bShowAllTabs);
    if (bShowAllTabs) {
        m_pPanel->RemoveClass("ShowSynergiesCondensed");
        m_pPanel->AddClass("ShowSynergies");
        m_pPanel->AddClass("ShowItems");
        m_pPanel->AddClass("ShowBattleStats");
    } else {
        constexpr int k_nItemsFirstMode = 8;
        if (g_nClientOverlayPhase == k_nItemsFirstMode && m_nField40 > 0) {
            m_pPanel->AddClass("ShowItems");
            m_pPanel->RemoveClass("ShowSynergies");
        } else {
            m_pPanel->SetHasClass("ShowSynergies", m_nField24 > 0);
            m_pPanel->RemoveClass("ShowItems");
        }
        m_pPanel->RemoveClass("ShowSynergiesCondensed");
        m_pPanel->RemoveClass("ShowBattleStats");
    }
    m_pPanel->ApplyStyles(true);
    return true;
}
