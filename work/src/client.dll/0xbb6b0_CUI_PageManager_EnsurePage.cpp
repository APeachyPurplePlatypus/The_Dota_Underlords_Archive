// src: str "CUI_PageManager::EnsurePage", "%s created page that doesn't auto-delete \"%s\"\n", "-ui_page_manager_auto_delete",
//      "-ui_page_manager_disable_auto_delete" (client.dll:0xbb6b0); panel types "DACCreditsPage", "DACPagePostGame",
//      "DACPatchNotesPage", "DACLoadoutPage", "DACHeropediaPage", "DACRewardsBattlePassPage", "DACPlayPage" from their
//      registrars (client.dll:0x5620..0x8f30); RTTI of the page classes; event names from their handler registrars.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_db_page_credits.h"
#include "../../include/source2/client_db_page_loadout.h"
#include "../../include/source2/client_dac_page_manager.h"

// Only what EnsurePage needs; the members of these pages are not reconstructed here.
class CDAC_DB_Page_PatchNotes : public CDAC_DB_Page {};
class CDAC_DB_Page_Heropedia : public CDAC_DB_Page {};
class CDAC_DB_Page_Rewards_BattlePass : public CDAC_DB_Page {};
class CDAC_DB_Page_Play : public CDAC_DB_Page {};

// PagePanelType<...>::s_symType src: client.dll 0x10a8658 Credits, 0x10a87c0 PostGame, 0x10a8744 PatchNotes,
// 0x10a8708 Loadout, 0x10a8660 Heropedia, 0x10a8824 Rewards_BattlePass, 0x10a874c Play

// guess: names. Loads the page's content; the result is the transition mode, 0 when the page cannot be shown.
int32_t PreparePage(CDAC_DB_Page_Credits* pPage);    // src: client.dll:0xb3a40
int32_t PreparePage(CDAC_DB_Page_PostGame* pPage);   // src: client.dll:0xd9250
int32_t PreparePage(CDAC_DB_Page_PatchNotes* pPage); // src: client.dll:0xcf930
int32_t PreparePage(CDAC_DB_Page_Loadout* pPage);    // src: client.dll:0xcbf30

panorama::IUIEvent* CreateUIEvent_DACShowCreditsPage(panorama::IUIPanelClient* pPanel);    // src: client.dll:0xb35a0
panorama::IUIEvent* CreateUIEvent_DACShowPostGame(panorama::IUIPanelClient* pPanel);       // src: client.dll:0xd6430
panorama::IUIEvent* CreateUIEvent_DACShowPatchNotesPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xcf670
panorama::IUIEvent* CreateUIEvent_DACShowLoadoutPage(panorama::IUIPanelClient* pPanel);    // src: client.dll:0xc86e0

// client.dll:0xbd880
template CDAC_DB_Page_Heropedia* CDACPageManager::EnsurePage<CDAC_DB_Page_Heropedia>();
// client.dll:0xec2b0
template CDAC_DB_Page_Rewards_BattlePass* CDACPageManager::EnsurePage<CDAC_DB_Page_Rewards_BattlePass>();
// client.dll:0xec440
template CDAC_DB_Page_Play* CDACPageManager::EnsurePage<CDAC_DB_Page_Play>();

// client.dll:0xbb6b0
bool CDACPageManager::OnShowCreditsPage() {
    CDAC_DB_Page_Credits* pPage = EnsurePage<CDAC_DB_Page_Credits>();
    if (int32_t nTransitionMode = PreparePage(pPage)) {
        panorama::IUIEvent* pShowEvent = CreateUIEvent_DACShowCreditsPage(this);
        ShowPage(pPage, pShowEvent, nTransitionMode);
    }
    return true;
}

// client.dll:0xeabe0
bool CDACPageManager::OnShowPostGame() {
    CDAC_DB_Page_PostGame* pPage = EnsurePage<CDAC_DB_Page_PostGame>();
    if (int32_t nTransitionMode = PreparePage(pPage)) {
        panorama::IUIEvent* pShowEvent = CreateUIEvent_DACShowPostGame(this);
        ShowPage(pPage, pShowEvent, nTransitionMode);
    }
    return true;
}

// client.dll:0xeae60
bool CDACPageManager::OnShowPatchNotesPage() {
    CDAC_DB_Page_PatchNotes* pPage = EnsurePage<CDAC_DB_Page_PatchNotes>();
    if (int32_t nTransitionMode = PreparePage(pPage)) {
        panorama::IUIEvent* pShowEvent = CreateUIEvent_DACShowPatchNotesPage(this);
        ShowPage(pPage, pShowEvent, nTransitionMode);
    }
    return true;
}

// client.dll:0xeb270
bool CDACPageManager::OnShowLoadoutPage() {
    CDAC_DB_Page_Loadout* pPage = EnsurePage<CDAC_DB_Page_Loadout>();
    if (int32_t nTransitionMode = PreparePage(pPage)) {
        panorama::IUIEvent* pShowEvent = CreateUIEvent_DACShowLoadoutPage(this);
        ShowPage(pPage, pShowEvent, nTransitionMode);
    }
    return true;
}
