#pragma once
// The page manager of the dashboard and its page factory (moved out of work/src/client.dll/0xbb6b0_CUI_PageManager_EnsurePage.cpp).
// src: str "CUI_PageManager::EnsurePage", "%s created page that doesn't auto-delete \"%s\"\n", "-ui_page_manager_auto_delete",
//      "-ui_page_manager_disable_auto_delete" (client.dll:0xbb6b0)
#include "client_ui_page_manager.h"
#include "tier0_commandline.h"

extern "C" __declspec(dllimport) bool Plat_NeedsLowFragmentation();
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

const char* PanoramaSymbolString(const panorama::CPanoramaSymbol* pSymbol); // guess: name. src: client.dll:0xaff650

// guess: name. The panel type a page class is registered under.
template <typename PAGE>
struct PagePanelType {
    static panorama::CPanoramaSymbol s_symType;
};
// guess: name. One static for every page type (client.dll:0x11a0fdc).
inline bool BAutoDeletePages() {
    static bool s_bAutoDelete = (Plat_NeedsLowFragmentation() || CommandLine()->HasParm("-ui_page_manager_auto_delete")) &&
                                !CommandLine()->HasParm("-ui_page_manager_disable_auto_delete");
    return s_bAutoDelete;
}

// guess: name. The page manager that owns the game's dashboard pages.
class CDACPageManager : public CUI_PageManager {
public:
    template <typename PAGE>
    PAGE* EnsurePage();
    void ShowPage(CUI_Page* pPage, panorama::IUIEvent* pShowEvent, int32_t nTransitionMode); // src: client.dll:0x93d8c0

    bool OnShowCreditsPage();
    bool OnShowPostGame();
    bool OnShowPatchNotesPage();
    bool OnShowLoadoutPage();
    bool OnShowZooPage();                                             // src: client.dll:0xea350 event "DACShowZooPage"
    bool OnShowUnderlordsPage();                                      // src: client.dll:0xea500 event "DACShowUnderlordsPage"
    bool OnShowSettingsPage();                                        // src: client.dll:0xea6c0 event "DACShowSettingsPage"
    bool OnShowChallengeWorldMapPage();                               // src: client.dll:0xbb870 event "DACShowChallengeWorldMapPage"
    bool OnShowRewardsBattlePassPage();                                // src: client.dll:0xea8e0 event "DACShowRewardsBattlePassPage"
    bool OnShowRewardsBattlePassPageOpenPurchase(bool bOpenPurchase); // src: client.dll:0xea870 event "DACShowRewardsBattlePassPage_OpenPurchase"
};

template <typename PAGE>
PAGE* CDACPageManager::EnsurePage() {
    const char* pszPageID = PanoramaSymbolString(&PagePanelType<PAGE>::s_symType);
    panorama::IUIPanel* pExistingPanel = m_pPanel->FindChild(pszPageID);
    PAGE* pExistingPage = pExistingPanel ? static_cast<PAGE*>(pExistingPanel->ClientPtr()) : nullptr;
    PAGE* pPage = pExistingPage;
    if (!pPage) {
        panorama::IUIEngine* pEngine = panorama::UIEngine();
        panorama::CPanoramaSymbol symType = PagePanelType<PAGE>::s_symType;
        pPage = static_cast<PAGE*>(pEngine->CreatePanel(&symType, pszPageID, UIPanel()));
    }
    if (BAutoDeletePages() && !pExistingPage && pPage && !pPage->BAutoDelete()) {
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
            LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "%s created page that doesn't auto-delete \"%s\"\n", "CUI_PageManager::EnsurePage", pszPageID);
    }
    return pPage;
}
