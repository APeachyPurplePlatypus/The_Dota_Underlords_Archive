#pragma once
// src: str ("DACViolatorManagerInitialized" @ 0xd56b10, "ClientUI_CloseDialog" @ 0xd56f48, "DOTAShowSteamVoiceSettings" @ 0xda6c68, "DACReceivedGCWelcome" @ 0xe34a40, "DACNewSteamAnnouncement" @ 0xe34aa8, "DACPriceSheetUpdated" @ 0xe34ac0, ... (24 events))
//      client.dll:0x243fe0..0x9461f0 (24 x 172 B)
// Canonical Panorama UI Violator/Dialog/Voice, GC/Connection/Modifiers, MarketData, and Client Tooltip zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACViolatorManagerInitialized(panorama::IUIPanelClient* pPanel); // src: client.dll:0x243ee0
extern panorama::IUIEvent* CreateUIEvent_ClientUI_CloseDialog(panorama::IUIPanelClient* pPanel); // src: client.dll:0x249690
extern panorama::IUIEvent* CreateUIEvent_DOTAShowSteamVoiceSettings(panorama::IUIPanelClient* pPanel); // src: client.dll:0x315f70
extern panorama::IUIEvent* CreateUIEvent_DACReceivedGCWelcome(panorama::IUIPanelClient* pPanel); // src: client.dll:0x6366c0
extern panorama::IUIEvent* CreateUIEvent_DACNewSteamAnnouncement(panorama::IUIPanelClient* pPanel); // src: client.dll:0x636870
extern panorama::IUIEvent* CreateUIEvent_DACPriceSheetUpdated(panorama::IUIPanelClient* pPanel); // src: client.dll:0x636a20
extern panorama::IUIEvent* CreateUIEvent_DACClientConnectionStateChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x636bd0
extern panorama::IUIEvent* CreateUIEvent_DACGACUpdated(panorama::IUIPanelClient* pPanel); // src: client.dll:0x6375e0
extern panorama::IUIEvent* CreateUIEvent_DACGameModifiersChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x637790
extern panorama::IUIEvent* CreateUIEvent_DACUpdateKeyBindingsText(panorama::IUIPanelClient* pPanel); // src: client.dll:0x6ba120
extern panorama::IUIEvent* CreateUIEvent_DACFriendDataChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x6c6090
extern panorama::IUIEvent* CreateUIEvent_MarketDataUpdated(panorama::IUIPanelClient* pPanel); // src: client.dll:0x939b30
extern panorama::IUIEvent* CreateUIEvent_GameSystemInit(panorama::IUIPanelClient* pPanel); // src: client.dll:0x93b300
extern panorama::IUIEvent* CreateUIEvent_GameSystemShutdown(panorama::IUIPanelClient* pPanel); // src: client.dll:0x93b4b0
extern panorama::IUIEvent* CreateUIEvent_PageManagerHistoryChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x93cf50
extern panorama::IUIEvent* CreateUIEvent_GenericConfirmFinished(panorama::IUIPanelClient* pPanel); // src: client.dll:0x93fc00
extern panorama::IUIEvent* CreateUIEvent_GenericPopupTextEntryFinished(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9410a0
extern panorama::IUIEvent* CreateUIEvent_PopupBlurBackgroundClicked(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9412e0
extern panorama::IUIEvent* CreateUIEvent_PopupEnableButtons(panorama::IUIPanelClient* pPanel); // src: client.dll:0x941690
extern panorama::IUIEvent* CreateUIEvent_DismissToast(panorama::IUIPanelClient* pPanel); // src: client.dll:0x943fd0
extern panorama::IUIEvent* CreateUIEvent_ToastShown(panorama::IUIPanelClient* pPanel); // src: client.dll:0x944180
extern panorama::IUIEvent* CreateUIEvent_ToastManagerCheckShowNewToasts(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9447d0
extern panorama::IUIEvent* CreateUIEvent_UIHideTextTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x13b890
extern panorama::IUIEvent* CreateUIEvent_UIHideTitleImageTextTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x9460f0

panorama::IUIEvent* ParseUIEvent_DACViolatorManagerInitialized(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x243fe0
panorama::IUIEvent* ParseUIEvent_ClientUI_CloseDialog(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x249790
panorama::IUIEvent* ParseUIEvent_DOTAShowSteamVoiceSettings(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x316070
panorama::IUIEvent* ParseUIEvent_DACReceivedGCWelcome(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x6367c0
panorama::IUIEvent* ParseUIEvent_DACNewSteamAnnouncement(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x636970
panorama::IUIEvent* ParseUIEvent_DACPriceSheetUpdated(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x636b20
panorama::IUIEvent* ParseUIEvent_DACClientConnectionStateChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x636cd0
panorama::IUIEvent* ParseUIEvent_DACGACUpdated(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x6376e0
panorama::IUIEvent* ParseUIEvent_DACGameModifiersChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x637890
panorama::IUIEvent* ParseUIEvent_DACUpdateKeyBindingsText(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x6ba220
panorama::IUIEvent* ParseUIEvent_DACFriendDataChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x6c6190
panorama::IUIEvent* ParseUIEvent_MarketDataUpdated(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x939c30
panorama::IUIEvent* ParseUIEvent_GameSystemInit(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x93b400
panorama::IUIEvent* ParseUIEvent_GameSystemShutdown(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x93b5b0
panorama::IUIEvent* ParseUIEvent_PageManagerHistoryChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x93d050
panorama::IUIEvent* ParseUIEvent_GenericConfirmFinished(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x93fd00
panorama::IUIEvent* ParseUIEvent_GenericPopupTextEntryFinished(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9411a0
panorama::IUIEvent* ParseUIEvent_PopupBlurBackgroundClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9413e0
panorama::IUIEvent* ParseUIEvent_PopupEnableButtons(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x941790
panorama::IUIEvent* ParseUIEvent_DismissToast(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9440d0
panorama::IUIEvent* ParseUIEvent_ToastShown(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x944280
panorama::IUIEvent* ParseUIEvent_ToastManagerCheckShowNewToasts(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9448d0
panorama::IUIEvent* ParseUIEvent_UIHideTextTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x945ce0
panorama::IUIEvent* ParseUIEvent_UIHideTitleImageTextTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x9461f0
