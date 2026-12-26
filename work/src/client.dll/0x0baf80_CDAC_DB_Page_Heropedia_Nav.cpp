// src: RTTI (.?AVCDAC_DB_Page_Heropedia@@ in client.dll)
//      str ("HowToPlayContainer", "HowToPlayTabContainer", "SeasonButtonContainer",
//           "SeasonTabContainer", "CreepsButtonContainer", "CreepsTabContainer",
//           "SynergiesButtonContainer", "SynergiesTabContainer", "UnderlordsButtonContainer",
//           "UnderlordsTabContainer", "HeroesButtonContainer", "HeroesTabContainer")
//      client.dll:0x0baf80, 0x0bb060, 0x0bb140, 0x0bb330, 0x0bb410, 0x0bb4f0, 0x0bb5d0
// Reconstructed Panorama UI Heropedia page navigation handlers.

#include "../../include/source2/client_panorama_heropedia_nav.h"

static inline void SwitchHeropediaTabs(CDAC_DB_Page_Heropedia* pPage, const char* pszButtonClass, const char* pszTabClass) {
    panorama::CPanoramaSymbol symButton = g_SymHeropediaButtonClass.Get();
    pPage->m_pPanel->SwitchClass(symButton, pszButtonClass);
    panorama::CPanoramaSymbol symTab = g_SymHeropediaTabClass.Get();
    pPage->m_pPanel->SwitchClass(symTab, pszTabClass);
}

bool CDACHeropediaPageController::OnShowHeropediaHowToPlay() {
    CDAC_DB_Page_Heropedia* pPage = EnsureHeropediaPage();
    CDACHeropediaDirtySubPage* pSub = pPage->m_pHowToPlaySubPage;
    if (!pSub->m_bDirty) {
        pSub->m_bDirty = true;
    }
    SwitchHeropediaTabs(pPage, "HowToPlayContainer", "HowToPlayTabContainer");
    void* pContext = GetHowToPlayPageContext();
    ShowPage(pPage, pContext, 2);
    return true;
}

bool CDACHeropediaPageController::OnShowHeropediaSeasonPage() {
    CDAC_DB_Page_Heropedia* pPage = EnsureHeropediaPage();
    CDACHeropediaDirtySubPage* pSub = pPage->m_pSeasonSubPage;
    if (!pSub->m_bDirty) {
        pSub->m_bDirty = true;
    }
    SwitchHeropediaTabs(pPage, "SeasonButtonContainer", "SeasonTabContainer");
    void* pContext = GetSeasonPageContext();
    ShowPage(pPage, pContext, 2);
    return true;
}

bool CDACHeropediaPageController::OnShowHeropediaCreepsPage() {
    CDAC_DB_Page_Heropedia* pPage = EnsureHeropediaPage();
    pPage->m_pCreepsSubPage->EnsurePopulated();
    SwitchHeropediaTabs(pPage, "CreepsButtonContainer", "CreepsTabContainer");
    void* pContext = GetCreepsPageContext();
    ShowPage(pPage, pContext, 2);
    return true;
}

bool CDACHeropediaPageController::OnShowHeropediaSynergiesPage() {
    CDAC_DB_Page_Heropedia* pPage = EnsureHeropediaPage();
    pPage->m_pSynergiesSubPage->EnsurePopulated();
    SwitchHeropediaTabs(pPage, "SynergiesButtonContainer", "SynergiesTabContainer");
    void* pContext = GetSynergiesPageContext();
    ShowPage(pPage, pContext, 2);
    return true;
}

bool CDACHeropediaPageController::OnShowHeropediaUnderlordsPage() {
    CDAC_DB_Page_Heropedia* pPage = EnsureHeropediaPage();
    pPage->m_pUnderlordsSubPage->EnsurePopulated();
    SwitchHeropediaTabs(pPage, "UnderlordsButtonContainer", "UnderlordsTabContainer");
    void* pContext = GetUnderlordsPageContext();
    ShowPage(pPage, pContext, 2);
    return true;
}

bool CDACHeropediaPageController::OnShowHeropediaHeroesPage() {
    CDAC_DB_Page_Heropedia* pPage = EnsureHeropediaPage();
    pPage->m_pHeroesSubPage->EnsurePopulated();
    SwitchHeropediaTabs(pPage, "HeroesButtonContainer", "HeroesTabContainer");
    void* pContext = GetHeroesPageContext();
    ShowPage(pPage, pContext, 2);
    return true;
}

bool CDACHeropediaPageController::OnShowHeropediaPage() {
    CDAC_DB_Page_Heropedia* pPage = EnsureHeropediaPage();
    CDACHeropediaDirtySubPage* pSub = pPage->m_pHowToPlaySubPage;
    if (!pSub->m_bDirty) {
        pSub->m_bDirty = true;
    }
    SwitchHeropediaTabs(pPage, "HowToPlayContainer", "HowToPlayTabContainer");
    void* pContext = GetRootHeropediaPageContext();
    ShowPage(pPage, pContext, 2);
    return true;
}
