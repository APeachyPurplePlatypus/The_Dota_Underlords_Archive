// src: RTTI .?AVCDAC_UI_PopupManager@@ (client.dll): constructor; str "".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p9_dac_ui_popupmanager.h"

using namespace panorama;

// client.dll:0x1c31a0
CDAC_UI_PopupManager::CDAC_UI_PopupManager(CPanel2D* pParent, const char* pchPanelID)
    : CUI_PopupManager(pParent, pchPanelID)
{
    RegisterForUnhandledEvent(g_Event_DACShowHeroPopup, this, &CDAC_UI_PopupManager::OnShowHeroPopup);
    RegisterForUnhandledEvent(g_Event_DACShowHeropediaSynergyPopup, this, &CDAC_UI_PopupManager::OnShowHeropediaSynergyPopup);
    RegisterForUnhandledEvent(g_Event_DACShowPrestigeItemPopup, this, &CDAC_UI_PopupManager::OnShowPrestigeItemPopup);
    RegisterForUnhandledEvent(g_Event_DACShowItemPopup, this, &CDAC_UI_PopupManager::OnShowItemPopup);
    RegisterForUnhandledEvent(g_Event_DACShowSynergyPopup, this, &CDAC_UI_PopupManager::OnShowSynergyPopup);
    RegisterForUnhandledEvent(g_Event_DACShowUnderlordAbilityPopup, this, &CDAC_UI_PopupManager::OnShowUnderlordAbilityPopup);
    RegisterForUnhandledEvent(g_Event_DACShowSeason0IntroPopup, this, &CDAC_UI_PopupManager::OnShowSeason0IntroPopup);
    RegisterForUnhandledEvent(g_Event_DACShowJullIntroPopup, this, &CDAC_UI_PopupManager::OnShowJullIntroPopup);
    RegisterForUnhandledEvent(g_Event_DACShowTutorialIntroPopup, this, &CDAC_UI_PopupManager::OnShowTutorialIntroPopup);
    RegisterForUnhandledEvent(g_Event_DACShowGameModePickerPopup, this, &CDAC_UI_PopupManager::OnShowGameModePickerPopup);
    RegisterForUnhandledEvent(g_Event_DACShowPuzzleVictoryPopup, this, &CDAC_UI_PopupManager::OnShowPuzzleVictoryPopup);
    RegisterForUnhandledEvent(g_Event_DACShowWeeklyChallengePopup, this, &CDAC_UI_PopupManager::OnShowWeeklyChallengePopup);
}
