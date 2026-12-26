#pragma once
// src: str ("DACBuyEXP" @ 0xd2b508, "DACDeselectUnit" @ 0xd2b560, "DACReturnUnitToBench" @ 0xd2b548, "DACSellUnit" @ 0xd2b538, "DACSendUnit" @ 0xd2b528, "DACToggleChat" @ 0xd2c1b8, ... (30 events))
//      client.dll:0x12fb40..0x136360 (30 x 172 B)
// Canonical Panorama UI HUD Unit, Bench, Combat, Dragging, DebugDropdown, and PlayerState/Leaderboard zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACBuyEXP(panorama::IUIPanelClient* pPanel); // src: client.dll:0x12fa40
extern panorama::IUIEvent* CreateUIEvent_DACDeselectUnit(panorama::IUIPanelClient* pPanel); // src: client.dll:0x12fe20
extern panorama::IUIEvent* CreateUIEvent_DACReturnUnitToBench(panorama::IUIPanelClient* pPanel); // src: client.dll:0x12ffd0
extern panorama::IUIEvent* CreateUIEvent_DACSellUnit(panorama::IUIPanelClient* pPanel); // src: client.dll:0x130180
extern panorama::IUIEvent* CreateUIEvent_DACSendUnit(panorama::IUIPanelClient* pPanel); // src: client.dll:0x130330
extern panorama::IUIEvent* CreateUIEvent_DACToggleChat(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1308d0
extern panorama::IUIEvent* CreateUIEvent_DACEvaluateEndGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0x131680
extern panorama::IUIEvent* CreateUIEvent_DACDebugCombinedDropdownMouseOver(panorama::IUIPanelClient* pPanel); // src: client.dll:0x131a10
extern panorama::IUIEvent* CreateUIEvent_DACDebugCombinedDropdownMouseOut(panorama::IUIPanelClient* pPanel); // src: client.dll:0x131bc0
extern panorama::IUIEvent* CreateUIEvent_DACDebugBotDropdownMouseOver(panorama::IUIPanelClient* pPanel); // src: client.dll:0x131d70
extern panorama::IUIEvent* CreateUIEvent_DACDebugBotDropdownMouseOut(panorama::IUIPanelClient* pPanel); // src: client.dll:0x131f20
extern panorama::IUIEvent* CreateUIEvent_DACDebugMenuOpened(panorama::IUIPanelClient* pPanel); // src: client.dll:0x132490
extern panorama::IUIEvent* CreateUIEvent_DACStartDraggingShopUnit(panorama::IUIPanelClient* pPanel); // src: client.dll:0x132640
extern panorama::IUIEvent* CreateUIEvent_DACStopDraggingShopUnit(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1327f0
extern panorama::IUIEvent* CreateUIEvent_DACTimerChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1329a0
extern panorama::IUIEvent* CreateUIEvent_DACCombatSimEnded(panorama::IUIPanelClient* pPanel); // src: client.dll:0x132ba0
extern panorama::IUIEvent* CreateUIEvent_DACStartCombatMusic(panorama::IUIPanelClient* pPanel); // src: client.dll:0x132d50
extern panorama::IUIEvent* CreateUIEvent_DACStartPostCombatMusic(panorama::IUIPanelClient* pPanel); // src: client.dll:0x132f00
extern panorama::IUIEvent* CreateUIEvent_DACStopDraggingUnit(panorama::IUIPanelClient* pPanel); // src: client.dll:0x133290
extern panorama::IUIEvent* CreateUIEvent_DACStopDraggingItem(panorama::IUIPanelClient* pPanel); // src: client.dll:0x133620
extern panorama::IUIEvent* CreateUIEvent_DACUpdateSelectedPlayerData(panorama::IUIPanelClient* pPanel); // src: client.dll:0x135330
extern panorama::IUIEvent* CreateUIEvent_DACUpdateLocalPlayerData(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1354e0
extern panorama::IUIEvent* CreateUIEvent_DACUpdateLocalPlayerTeamMemberData(panorama::IUIPanelClient* pPanel); // src: client.dll:0x135690
extern panorama::IUIEvent* CreateUIEvent_DACSelectedPlayerChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x135840
extern panorama::IUIEvent* CreateUIEvent_DACUpdateLeaderboard(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1359f0
extern panorama::IUIEvent* CreateUIEvent_DACUpdateLeaderboardIncremental(panorama::IUIPanelClient* pPanel); // src: client.dll:0x135ba0
extern panorama::IUIEvent* CreateUIEvent_DACHudCopyBoardState(panorama::IUIPanelClient* pPanel); // src: client.dll:0x135d50
extern panorama::IUIEvent* CreateUIEvent_DACSelectedPlayerLeveledUp(panorama::IUIPanelClient* pPanel); // src: client.dll:0x135f00
extern panorama::IUIEvent* CreateUIEvent_DACSelectedPlayerUnderlordTalentsChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1360b0
extern panorama::IUIEvent* CreateUIEvent_DACPrivatePlayerStateUpdated(panorama::IUIPanelClient* pPanel); // src: client.dll:0x136260

panorama::IUIEvent* ParseUIEvent_DACBuyEXP(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x12fb40
panorama::IUIEvent* ParseUIEvent_DACDeselectUnit(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x12ff20
panorama::IUIEvent* ParseUIEvent_DACReturnUnitToBench(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1300d0
panorama::IUIEvent* ParseUIEvent_DACSellUnit(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x130280
panorama::IUIEvent* ParseUIEvent_DACSendUnit(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x130430
panorama::IUIEvent* ParseUIEvent_DACToggleChat(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1309d0
panorama::IUIEvent* ParseUIEvent_DACEvaluateEndGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x131780
panorama::IUIEvent* ParseUIEvent_DACDebugCombinedDropdownMouseOver(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x131b10
panorama::IUIEvent* ParseUIEvent_DACDebugCombinedDropdownMouseOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x131cc0
panorama::IUIEvent* ParseUIEvent_DACDebugBotDropdownMouseOver(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x131e70
panorama::IUIEvent* ParseUIEvent_DACDebugBotDropdownMouseOut(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x132020
panorama::IUIEvent* ParseUIEvent_DACDebugMenuOpened(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x132590
panorama::IUIEvent* ParseUIEvent_DACStartDraggingShopUnit(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x132740
panorama::IUIEvent* ParseUIEvent_DACStopDraggingShopUnit(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1328f0
panorama::IUIEvent* ParseUIEvent_DACTimerChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x132aa0
panorama::IUIEvent* ParseUIEvent_DACCombatSimEnded(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x132ca0
panorama::IUIEvent* ParseUIEvent_DACStartCombatMusic(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x132e50
panorama::IUIEvent* ParseUIEvent_DACStartPostCombatMusic(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x133000
panorama::IUIEvent* ParseUIEvent_DACStopDraggingUnit(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x133390
panorama::IUIEvent* ParseUIEvent_DACStopDraggingItem(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x133720
panorama::IUIEvent* ParseUIEvent_DACUpdateSelectedPlayerData(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x135430
panorama::IUIEvent* ParseUIEvent_DACUpdateLocalPlayerData(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1355e0
panorama::IUIEvent* ParseUIEvent_DACUpdateLocalPlayerTeamMemberData(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x135790
panorama::IUIEvent* ParseUIEvent_DACSelectedPlayerChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x135940
panorama::IUIEvent* ParseUIEvent_DACUpdateLeaderboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x135af0
panorama::IUIEvent* ParseUIEvent_DACUpdateLeaderboardIncremental(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x135ca0
panorama::IUIEvent* ParseUIEvent_DACHudCopyBoardState(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x135e50
panorama::IUIEvent* ParseUIEvent_DACSelectedPlayerLeveledUp(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x136000
panorama::IUIEvent* ParseUIEvent_DACSelectedPlayerUnderlordTalentsChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1361b0
panorama::IUIEvent* ParseUIEvent_DACPrivatePlayerStateUpdated(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x136360
