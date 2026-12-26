#pragma once
// src: str ("DACItemSlotDigitalNavigateHover" @ 0xd2f230, "DACItemSlotDigitalNavigateStart" @ 0xd2f300, "DACItemSlotDigitalNavigateCancel" @ 0xd2f278, "DACItemSlotDigitalNavigateSelect" @ 0xd2f250, "DACTutorialRerollShop" @ 0xd2eea8, "DACTutorialFinished" @ 0xd2ee90, ... (11 events))
//      client.dll:0x162380..0x16dc40 (11 x 172 B)
// Canonical Panorama UI ItemSlot Navigation, Tutorial, and ItemChoice/Mulligan zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACItemSlotDigitalNavigateHover(panorama::IUIPanelClient* pPanel); // src: client.dll:0x162280
extern panorama::IUIEvent* CreateUIEvent_DACItemSlotDigitalNavigateStart(panorama::IUIPanelClient* pPanel); // src: client.dll:0x162430
extern panorama::IUIEvent* CreateUIEvent_DACItemSlotDigitalNavigateCancel(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1625e0
extern panorama::IUIEvent* CreateUIEvent_DACItemSlotDigitalNavigateSelect(panorama::IUIPanelClient* pPanel); // src: client.dll:0x162790
extern panorama::IUIEvent* CreateUIEvent_DACTutorialRerollShop(panorama::IUIPanelClient* pPanel); // src: client.dll:0x165180
extern panorama::IUIEvent* CreateUIEvent_DACTutorialFinished(panorama::IUIPanelClient* pPanel); // src: client.dll:0x165330
extern panorama::IUIEvent* CreateUIEvent_DACTutorialAdvanceCombat(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1654e0
extern panorama::IUIEvent* CreateUIEvent_DACToggleItemChoiceVisibility(panorama::IUIPanelClient* pPanel); // src: client.dll:0x16d610
extern panorama::IUIEvent* CreateUIEvent_DACItemMulligan(panorama::IUIPanelClient* pPanel); // src: client.dll:0x16d7c0
extern panorama::IUIEvent* CreateUIEvent_DACDebugToggleItemChoiceRewardPicker(panorama::IUIPanelClient* pPanel); // src: client.dll:0x16d980
extern panorama::IUIEvent* CreateUIEvent_DACItemSelectAcceptChoices(panorama::IUIPanelClient* pPanel); // src: client.dll:0x16db40

panorama::IUIEvent* ParseUIEvent_DACItemSlotDigitalNavigateHover(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x162380
panorama::IUIEvent* ParseUIEvent_DACItemSlotDigitalNavigateStart(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x162530
panorama::IUIEvent* ParseUIEvent_DACItemSlotDigitalNavigateCancel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1626e0
panorama::IUIEvent* ParseUIEvent_DACItemSlotDigitalNavigateSelect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x162890
panorama::IUIEvent* ParseUIEvent_DACTutorialRerollShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x165280
panorama::IUIEvent* ParseUIEvent_DACTutorialFinished(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x165430
panorama::IUIEvent* ParseUIEvent_DACTutorialAdvanceCombat(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1655e0
panorama::IUIEvent* ParseUIEvent_DACToggleItemChoiceVisibility(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x16d710
panorama::IUIEvent* ParseUIEvent_DACItemMulligan(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x16d8c0
panorama::IUIEvent* ParseUIEvent_DACDebugToggleItemChoiceRewardPicker(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x16da80
panorama::IUIEvent* ParseUIEvent_DACItemSelectAcceptChoices(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x16dc40
