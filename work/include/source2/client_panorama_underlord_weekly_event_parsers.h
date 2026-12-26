#pragma once
// src: str ("DACOpenTurboShop" @ 0xd54690, "DACCloseTurboShop" @ 0xd546a8, "DACTurboShopMulligan" @ 0xd54658, "DACUnderlordConfigActive" @ 0xd54810, "DACUnderlordActivate" @ 0xd547e0, "DACUnderlordConfigBrowseTalents" @ 0xd54830, ... (28 events))
//      client.dll:0x226f70..0x23db40 (28 x 172 B)
// Canonical Panorama UI TurboShop, Underlord Config/Picker/Status, Unit Legendary, VSScreen, and Weekly/CourierRace zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACOpenTurboShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x148bc0
extern panorama::IUIEvent* CreateUIEvent_DACCloseTurboShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x227020
extern panorama::IUIEvent* CreateUIEvent_DACTurboShopMulligan(panorama::IUIPanelClient* pPanel); // src: client.dll:0x227290
extern panorama::IUIEvent* CreateUIEvent_DACUnderlordConfigActive(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2289b0
extern panorama::IUIEvent* CreateUIEvent_DACUnderlordActivate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x228b60
extern panorama::IUIEvent* CreateUIEvent_DACUnderlordConfigBrowseTalents(panorama::IUIPanelClient* pPanel); // src: client.dll:0x228d10
extern panorama::IUIEvent* CreateUIEvent_DACUnderlordPlayMonologue(panorama::IUIPanelClient* pPanel); // src: client.dll:0x228ec0
extern panorama::IUIEvent* CreateUIEvent_DACOpenUnderlordPicker(panorama::IUIPanelClient* pPanel); // src: client.dll:0x22a6a0
extern panorama::IUIEvent* CreateUIEvent_DACCloseUnderlordPicker(panorama::IUIPanelClient* pPanel); // src: client.dll:0x22a850
extern panorama::IUIEvent* CreateUIEvent_DACRefreshUnderlordDisplay(panorama::IUIPanelClient* pPanel); // src: client.dll:0x22aa10
extern panorama::IUIEvent* CreateUIEvent_DACUnderlordPickerAllowInput(panorama::IUIPanelClient* pPanel); // src: client.dll:0x22b020
extern panorama::IUIEvent* CreateUIEvent_DACForceUnderlordUpdate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x22b1d0
extern panorama::IUIEvent* CreateUIEvent_DACUnderlordStatusShowTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x22ede0
extern panorama::IUIEvent* CreateUIEvent_DACUnderlordStatusHideTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x22ef90
extern panorama::IUIEvent* CreateUIEvent_DACHideModifierIconTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2321f0
extern panorama::IUIEvent* CreateUIEvent_DACUnitShowLegendaryTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x232990
extern panorama::IUIEvent* CreateUIEvent_DACUnitHideLegendaryTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x232b40
extern panorama::IUIEvent* CreateUIEvent_DACUnitActivateLegendaryPopup(panorama::IUIPanelClient* pPanel); // src: client.dll:0x232cf0
extern panorama::IUIEvent* CreateUIEvent_DACShowVSScreen(panorama::IUIPanelClient* pPanel); // src: client.dll:0x23a410
extern panorama::IUIEvent* CreateUIEvent_DACHideVSScreen(panorama::IUIPanelClient* pPanel); // src: client.dll:0x23a5c0
extern panorama::IUIEvent* CreateUIEvent_DACForceShowVSScreen(panorama::IUIPanelClient* pPanel); // src: client.dll:0x23a770
extern panorama::IUIEvent* CreateUIEvent_DACForceHideVSScreen(panorama::IUIPanelClient* pPanel); // src: client.dll:0x23a920
extern panorama::IUIEvent* CreateUIEvent_DACClaimWeeklyChallenge(panorama::IUIPanelClient* pPanel); // src: client.dll:0x23cff0
extern panorama::IUIEvent* CreateUIEvent_DACStartWeeklyPuzzle(panorama::IUIPanelClient* pPanel); // src: client.dll:0x23d1a0
extern panorama::IUIEvent* CreateUIEvent_DACStartWeeklyStreetFight(panorama::IUIPanelClient* pPanel); // src: client.dll:0x23d350
extern panorama::IUIEvent* CreateUIEvent_DACShowGameModeSelect(panorama::IUIPanelClient* pPanel); // src: client.dll:0x23d500
extern panorama::IUIEvent* CreateUIEvent_DACStartCourierRace(panorama::IUIPanelClient* pPanel); // src: client.dll:0x23d6b0
extern panorama::IUIEvent* CreateUIEvent_DACFinishCourierRace(panorama::IUIPanelClient* pPanel); // src: client.dll:0x23da40

panorama::IUIEvent* ParseUIEvent_DACOpenTurboShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x226f70
panorama::IUIEvent* ParseUIEvent_DACCloseTurboShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x227120
panorama::IUIEvent* ParseUIEvent_DACTurboShopMulligan(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x227390
panorama::IUIEvent* ParseUIEvent_DACUnderlordConfigActive(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x228ab0
panorama::IUIEvent* ParseUIEvent_DACUnderlordActivate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x228c60
panorama::IUIEvent* ParseUIEvent_DACUnderlordConfigBrowseTalents(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x228e10
panorama::IUIEvent* ParseUIEvent_DACUnderlordPlayMonologue(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x228fc0
panorama::IUIEvent* ParseUIEvent_DACOpenUnderlordPicker(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x22a7a0
panorama::IUIEvent* ParseUIEvent_DACCloseUnderlordPicker(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x22a950
panorama::IUIEvent* ParseUIEvent_DACRefreshUnderlordDisplay(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x22ab10
panorama::IUIEvent* ParseUIEvent_DACUnderlordPickerAllowInput(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x22b120
panorama::IUIEvent* ParseUIEvent_DACForceUnderlordUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x22b2d0
panorama::IUIEvent* ParseUIEvent_DACUnderlordStatusShowTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x22eee0
panorama::IUIEvent* ParseUIEvent_DACUnderlordStatusHideTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x22f090
panorama::IUIEvent* ParseUIEvent_DACHideModifierIconTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x2322f0
panorama::IUIEvent* ParseUIEvent_DACUnitShowLegendaryTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x232a90
panorama::IUIEvent* ParseUIEvent_DACUnitHideLegendaryTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x232c40
panorama::IUIEvent* ParseUIEvent_DACUnitActivateLegendaryPopup(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x232df0
panorama::IUIEvent* ParseUIEvent_DACShowVSScreen(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x23a510
panorama::IUIEvent* ParseUIEvent_DACHideVSScreen(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x23a6c0
panorama::IUIEvent* ParseUIEvent_DACForceShowVSScreen(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x23a870
panorama::IUIEvent* ParseUIEvent_DACForceHideVSScreen(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x23aa20
panorama::IUIEvent* ParseUIEvent_DACClaimWeeklyChallenge(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x23d0f0
panorama::IUIEvent* ParseUIEvent_DACStartWeeklyPuzzle(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x23d2a0
panorama::IUIEvent* ParseUIEvent_DACStartWeeklyStreetFight(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x23d450
panorama::IUIEvent* ParseUIEvent_DACShowGameModeSelect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x23d600
panorama::IUIEvent* ParseUIEvent_DACStartCourierRace(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x23d7b0
panorama::IUIEvent* ParseUIEvent_DACFinishCourierRace(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x23db40
