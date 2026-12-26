#pragma once
// src: str ("KeyBinderNewBind" @ 0xd4a748, "DACClearKeybinding" @ 0xd4a730, "DACApplyResolutionChoice" @ 0xd4a908, "DACSetVideoDefaults" @ 0xd4a8f0, "DACSetAudioDefaults" @ 0xd4a8d8, "DACSetVSync" @ 0xd4a8c8, ... (31 events))
//      client.dll:0x202540..0x20f910 (31 x 172 B)
// Canonical Panorama UI KeyBinder, Settings, Support Upload, Shop, and Synergy/Talent Tooltip zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_KeyBinderNewBind(panorama::IUIPanelClient* pPanel); // src: client.dll:0x202440
extern panorama::IUIEvent* CreateUIEvent_DACClearKeybinding(panorama::IUIPanelClient* pPanel); // src: client.dll:0x202690
extern panorama::IUIEvent* CreateUIEvent_DACApplyResolutionChoice(panorama::IUIPanelClient* pPanel); // src: client.dll:0x203810
extern panorama::IUIEvent* CreateUIEvent_DACSetVideoDefaults(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2039c0
extern panorama::IUIEvent* CreateUIEvent_DACSetAudioDefaults(panorama::IUIPanelClient* pPanel); // src: client.dll:0x203b70
extern panorama::IUIEvent* CreateUIEvent_DACSetVSync(panorama::IUIPanelClient* pPanel); // src: client.dll:0x203d20
extern panorama::IUIEvent* CreateUIEvent_DACSetAutoDeploy(panorama::IUIPanelClient* pPanel); // src: client.dll:0x203ed0
extern panorama::IUIEvent* CreateUIEvent_DACSetLowViolence(panorama::IUIPanelClient* pPanel); // src: client.dll:0x204080
extern panorama::IUIEvent* CreateUIEvent_DACSetGrass(panorama::IUIPanelClient* pPanel); // src: client.dll:0x204230
extern panorama::IUIEvent* CreateUIEvent_DACSetNormalMaps(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2043e0
extern panorama::IUIEvent* CreateUIEvent_DACSettingsChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x204950
extern panorama::IUIEvent* CreateUIEvent_DACUpdateIOSMute(panorama::IUIPanelClient* pPanel); // src: client.dll:0x204b00
extern panorama::IUIEvent* CreateUIEvent_DACSetFullscreenFocusBehavior(panorama::IUIPanelClient* pPanel); // src: client.dll:0x204de0
extern panorama::IUIEvent* CreateUIEvent_DACOpenMicSettingChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x204f90
extern panorama::IUIEvent* CreateUIEvent_DACUpdateColorblindSetting(panorama::IUIPanelClient* pPanel); // src: client.dll:0x205140
extern panorama::IUIEvent* CreateUIEvent_DACUploadSaveGameToSupport(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2052f0
extern panorama::IUIEvent* CreateUIEvent_DACUploadConsoleLogToSupport(panorama::IUIPanelClient* pPanel); // src: client.dll:0x2054a0
extern panorama::IUIEvent* CreateUIEvent_DACDumpMemoryStats(panorama::IUIPanelClient* pPanel); // src: client.dll:0x205650
extern panorama::IUIEvent* CreateUIEvent_DACTriggerMemoryWarning(panorama::IUIPanelClient* pPanel); // src: client.dll:0x205800
extern panorama::IUIEvent* CreateUIEvent_DACToggleShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x20d970
extern panorama::IUIEvent* CreateUIEvent_DACOpenShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1488c0
extern panorama::IUIEvent* CreateUIEvent_DACCloseShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1489c0
extern panorama::IUIEvent* CreateUIEvent_DACRerollShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x20e140
extern panorama::IUIEvent* CreateUIEvent_DACToggleLockShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x20e6b0
extern panorama::IUIEvent* CreateUIEvent_DACShopVisibilityChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1db4c0
extern panorama::IUIEvent* CreateUIEvent_DACSynergyIconShowTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x20eb00
extern panorama::IUIEvent* CreateUIEvent_DACSynergyIconHideTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x20ecb0
extern panorama::IUIEvent* CreateUIEvent_DACSynergyIconActivate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x20ee60
extern panorama::IUIEvent* CreateUIEvent_DACShowTalentInfoTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x20f200
extern panorama::IUIEvent* CreateUIEvent_DACHideTalentInfoTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x20f3b0
extern panorama::IUIEvent* CreateUIEvent_DACHideSynergyTooltip(panorama::IUIPanelClient* pPanel); // src: client.dll:0x20f810

panorama::IUIEvent* ParseUIEvent_KeyBinderNewBind(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x202540
panorama::IUIEvent* ParseUIEvent_DACClearKeybinding(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x202790
panorama::IUIEvent* ParseUIEvent_DACApplyResolutionChoice(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x203910
panorama::IUIEvent* ParseUIEvent_DACSetVideoDefaults(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x203ac0
panorama::IUIEvent* ParseUIEvent_DACSetAudioDefaults(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x203c70
panorama::IUIEvent* ParseUIEvent_DACSetVSync(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x203e20
panorama::IUIEvent* ParseUIEvent_DACSetAutoDeploy(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x203fd0
panorama::IUIEvent* ParseUIEvent_DACSetLowViolence(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x204180
panorama::IUIEvent* ParseUIEvent_DACSetGrass(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x204330
panorama::IUIEvent* ParseUIEvent_DACSetNormalMaps(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x2044e0
panorama::IUIEvent* ParseUIEvent_DACSettingsChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x204a50
panorama::IUIEvent* ParseUIEvent_DACUpdateIOSMute(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x204c00
panorama::IUIEvent* ParseUIEvent_DACSetFullscreenFocusBehavior(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x204ee0
panorama::IUIEvent* ParseUIEvent_DACOpenMicSettingChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x205090
panorama::IUIEvent* ParseUIEvent_DACUpdateColorblindSetting(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x205240
panorama::IUIEvent* ParseUIEvent_DACUploadSaveGameToSupport(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x2053f0
panorama::IUIEvent* ParseUIEvent_DACUploadConsoleLogToSupport(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x2055a0
panorama::IUIEvent* ParseUIEvent_DACDumpMemoryStats(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x205750
panorama::IUIEvent* ParseUIEvent_DACTriggerMemoryWarning(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x205900
panorama::IUIEvent* ParseUIEvent_DACToggleShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20da70
panorama::IUIEvent* ParseUIEvent_DACOpenShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20db20
panorama::IUIEvent* ParseUIEvent_DACCloseShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20dbd0
panorama::IUIEvent* ParseUIEvent_DACRerollShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20e240
panorama::IUIEvent* ParseUIEvent_DACToggleLockShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20e7b0
panorama::IUIEvent* ParseUIEvent_DACShopVisibilityChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20e860
panorama::IUIEvent* ParseUIEvent_DACSynergyIconShowTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20ec00
panorama::IUIEvent* ParseUIEvent_DACSynergyIconHideTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20edb0
panorama::IUIEvent* ParseUIEvent_DACSynergyIconActivate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20ef60
panorama::IUIEvent* ParseUIEvent_DACShowTalentInfoTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20f300
panorama::IUIEvent* ParseUIEvent_DACHideTalentInfoTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20f4b0
panorama::IUIEvent* ParseUIEvent_DACHideSynergyTooltip(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x20f910
