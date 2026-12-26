#pragma once
// src: str ("DACCloseFriendsButtonClicked" @ 0xd2b120, "DACManageFriendsClicked" @ 0xd2b1a8, "DACFriendCategoryClicked" @ 0xd2b188, "DACFriendCodeClicked" @ 0xd2b170, "DACFriendsPanelButtonClicked" @ 0xd2b150, "DACSwitchToGame" @ 0xd30550, ... (29 events))
//      client.dll:0x1426c0..0x148800 (29 x 172 B)
// Canonical Panorama UI Friends, Layout, Matchmaking, Party, Steam Session, SaveGame, and Navigation zero-argument event string parsers
// (reads client_panorama_event_parser_base.h and panorama_panel2d.h read-only).

#include "client_panorama_event_parser_base.h"

extern panorama::IUIEvent* CreateUIEvent_DACCloseFriendsButtonClicked(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1425c0
extern panorama::IUIEvent* CreateUIEvent_DACManageFriendsClicked(panorama::IUIPanelClient* pPanel); // src: client.dll:0x142770
extern panorama::IUIEvent* CreateUIEvent_DACFriendCategoryClicked(panorama::IUIPanelClient* pPanel); // src: client.dll:0x142920
extern panorama::IUIEvent* CreateUIEvent_DACFriendCodeClicked(panorama::IUIPanelClient* pPanel); // src: client.dll:0x142ad0
extern panorama::IUIEvent* CreateUIEvent_DACFriendsPanelButtonClicked(panorama::IUIPanelClient* pPanel); // src: client.dll:0x142c80
extern panorama::IUIEvent* CreateUIEvent_DACSwitchToGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc5fc0
extern panorama::IUIEvent* CreateUIEvent_DACSwitchToDashboard(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc60c0
extern panorama::IUIEvent* CreateUIEvent_DACResolutionChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x145b90
extern panorama::IUIEvent* CreateUIEvent_DACForceMobileLayoutChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x145d40
extern panorama::IUIEvent* CreateUIEvent_DACForceTouchInputChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x145ef0
extern panorama::IUIEvent* CreateUIEvent_DACScreenLayoutSizeChanged(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1460a0
extern panorama::IUIEvent* CreateUIEvent_DACCancelMatchmaking(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1462c0
extern panorama::IUIEvent* CreateUIEvent_DACPartySelectTeam(panorama::IUIPanelClient* pPanel); // src: client.dll:0xef530
extern panorama::IUIEvent* CreateUIEvent_DACPartyLeave(panorama::IUIPanelClient* pPanel); // src: client.dll:0xef630
extern panorama::IUIEvent* CreateUIEvent_DACMainUpdate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x146b20
extern panorama::IUIEvent* CreateUIEvent_DACSteamLogin(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc61c0
extern panorama::IUIEvent* CreateUIEvent_DACSteamReconnect(panorama::IUIPanelClient* pPanel); // src: client.dll:0x146d80
extern panorama::IUIEvent* CreateUIEvent_DACSteamLogout(panorama::IUIPanelClient* pPanel); // src: client.dll:0x146f30
extern panorama::IUIEvent* CreateUIEvent_DACToggleInvisibleMode(panorama::IUIPanelClient* pPanel); // src: client.dll:0x147540
extern panorama::IUIEvent* CreateUIEvent_DACGameDeactivate(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1478d0
extern panorama::IUIEvent* CreateUIEvent_DACRestartNewGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0x147a80
extern panorama::IUIEvent* CreateUIEvent_DACResumeSaveGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0xf0030
extern panorama::IUIEvent* CreateUIEvent_DACDeleteSaveGame(panorama::IUIPanelClient* pPanel); // src: client.dll:0xf0130
extern panorama::IUIEvent* CreateUIEvent_DACMaybeShowSeason1Intro(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc62c0
extern panorama::IUIEvent* CreateUIEvent_DACMapPropEditorPropAssigned(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc63c0
extern panorama::IUIEvent* CreateUIEvent_DACRewardPopupClosed(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1481f0
extern panorama::IUIEvent* CreateUIEvent_DACNavigateBack(panorama::IUIPanelClient* pPanel); // src: client.dll:0x1483a0
extern panorama::IUIEvent* CreateUIEvent_DACNavigateForward(panorama::IUIPanelClient* pPanel); // src: client.dll:0x148550
extern panorama::IUIEvent* CreateUIEvent_DACLeaveLobby(panorama::IUIPanelClient* pPanel); // src: client.dll:0x148700

panorama::IUIEvent* ParseUIEvent_DACCloseFriendsButtonClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1426c0
panorama::IUIEvent* ParseUIEvent_DACManageFriendsClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x142870
panorama::IUIEvent* ParseUIEvent_DACFriendCategoryClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x142a20
panorama::IUIEvent* ParseUIEvent_DACFriendCodeClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x142bd0
panorama::IUIEvent* ParseUIEvent_DACFriendsPanelButtonClicked(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x142d80
panorama::IUIEvent* ParseUIEvent_DACSwitchToGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x145a30
panorama::IUIEvent* ParseUIEvent_DACSwitchToDashboard(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x145ae0
panorama::IUIEvent* ParseUIEvent_DACResolutionChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x145c90
panorama::IUIEvent* ParseUIEvent_DACForceMobileLayoutChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x145e40
panorama::IUIEvent* ParseUIEvent_DACForceTouchInputChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x145ff0
panorama::IUIEvent* ParseUIEvent_DACScreenLayoutSizeChanged(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1461a0
panorama::IUIEvent* ParseUIEvent_DACCancelMatchmaking(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1463c0
panorama::IUIEvent* ParseUIEvent_DACPartySelectTeam(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x146640
panorama::IUIEvent* ParseUIEvent_DACPartyLeave(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1466f0
panorama::IUIEvent* ParseUIEvent_DACMainUpdate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x146c20
panorama::IUIEvent* ParseUIEvent_DACSteamLogin(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x146cd0
panorama::IUIEvent* ParseUIEvent_DACSteamReconnect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x146e80
panorama::IUIEvent* ParseUIEvent_DACSteamLogout(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x147030
panorama::IUIEvent* ParseUIEvent_DACToggleInvisibleMode(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x147640
panorama::IUIEvent* ParseUIEvent_DACGameDeactivate(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1479d0
panorama::IUIEvent* ParseUIEvent_DACRestartNewGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x147b80
panorama::IUIEvent* ParseUIEvent_DACResumeSaveGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x147c30
panorama::IUIEvent* ParseUIEvent_DACDeleteSaveGame(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x147ce0
panorama::IUIEvent* ParseUIEvent_DACMaybeShowSeason1Intro(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x148090
panorama::IUIEvent* ParseUIEvent_DACMapPropEditorPropAssigned(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x148140
panorama::IUIEvent* ParseUIEvent_DACRewardPopupClosed(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1482f0
panorama::IUIEvent* ParseUIEvent_DACNavigateBack(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x1484a0
panorama::IUIEvent* ParseUIEvent_DACNavigateForward(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x148650
panorama::IUIEvent* ParseUIEvent_DACLeaveLobby(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd); // src: client.dll:0x148800
