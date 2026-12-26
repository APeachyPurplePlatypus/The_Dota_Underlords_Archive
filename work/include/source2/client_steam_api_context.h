#pragma once
// src: imp (steam_api64.dll!SteamAPI_GetHSteamUser, steam_api64.dll!SteamInternal_FindOrCreateUserInterface)
//      str ("SteamUser023" @ 0xd167f8, "SteamFriends017" @ 0xd17e58, "STEAMAPPS_INTERFACE_VERSION008" @ 0xd2b3f8,
//           "STEAMHTTP_INTERFACE_VERSION003" @ 0xd39aa8, "STEAMREMOTESTORAGE_INTERFACE_VERSION016",
//           "STEAMUSERSTATS_INTERFACE_VERSION012", "SteamInput006", "SteamMatchMaking009",
//           "SteamMatchMakingServers002", "SteamMatchGameSearch001", "SteamNetworking006",
//           "STEAMSCREENSHOTS_INTERFACE_VERSION003", "STEAMMUSIC_INTERFACE_VERSION001",
//           "STEAMMUSICREMOTE_INTERFACE_VERSION001", "SteamController008", "STEAMUGC_INTERFACE_VERSION016",
//           "STEAMAPPLIST_INTERFACE_VERSION001", "STEAMHTMLSURFACE_INTERFACE_VERSION_005",
//           "STEAMINVENTORY_INTERFACE_V003", "STEAMVIDEO_INTERFACE_V002",
//           "STEAMPARENTALSETTINGS_INTERFACE_VERSION001", "STEAMUNIFIEDMESSAGES_INTERFACE_VERSION001")
//      client.dll:0x0c3d70..0x979660 (22 Steamworks SDK SteamInternal_ContextInit user-interface callbacks).
// Canonical Steamworks SDK user-interface accessor callbacks (standalone, 0 overlap with frozen headers).

#include <stdint.h>

extern "C" {
__declspec(dllimport) int32_t SteamAPI_GetHSteamUser();
__declspec(dllimport) void* SteamInternal_FindOrCreateUserInterface(int32_t hSteamUser, const char* pszVersion);
}

class ISteamUser;
class ISteamFriends;
class ISteamApps;
class ISteamHTTP;
class ISteamRemoteStorage;
class ISteamUserStats;
class ISteamInput;
class ISteamMatchmaking;
class ISteamMatchmakingServers;
class ISteamGameSearch;
class ISteamNetworking;
class ISteamScreenshots;
class ISteamMusic;
class ISteamMusicRemote;
class ISteamController;
class ISteamUGC;
class ISteamAppList;
class ISteamHTMLSurface;
class ISteamInventory;
class ISteamVideo;
class ISteamParentalSettings;
class ISteamUnifiedMessages;

void SteamAPI_Init_ISteamUser(ISteamUser** ppOut);                         // src: client.dll:0x0c3d70
void SteamAPI_Init_ISteamFriends(ISteamFriends** ppOut);                   // src: client.dll:0x0c80c0
void SteamAPI_Init_ISteamApps(ISteamApps** ppOut);                         // src: client.dll:0x0f5d90
void SteamAPI_Init_ISteamHTTP(ISteamHTTP** ppOut);                         // src: client.dll:0x12ee60
void SteamAPI_Init_ISteamRemoteStorage(ISteamRemoteStorage** ppOut);       // src: client.dll:0x3145b0
void SteamAPI_Init_ISteamUserStats(ISteamUserStats** ppOut);               // src: client.dll:0x3145e0
void SteamAPI_Init_ISteamInput(ISteamInput** ppOut);                       // src: client.dll:0x638df0
void SteamAPI_Init_ISteamMatchmaking(ISteamMatchmaking** ppOut);           // src: client.dll:0x94c040
void SteamAPI_Init_ISteamMatchmakingServers(ISteamMatchmakingServers** ppOut); // src: client.dll:0x94c070
void SteamAPI_Init_ISteamGameSearch(ISteamGameSearch** ppOut);             // src: client.dll:0x94c0a0
void SteamAPI_Init_ISteamNetworking(ISteamNetworking** ppOut);             // src: client.dll:0x94c0d0
void SteamAPI_Init_ISteamScreenshots(ISteamScreenshots** ppOut);           // src: client.dll:0x94c100
void SteamAPI_Init_ISteamMusic(ISteamMusic** ppOut);                       // src: client.dll:0x94c130
void SteamAPI_Init_ISteamMusicRemote(ISteamMusicRemote** ppOut);           // src: client.dll:0x94c160
void SteamAPI_Init_ISteamController(ISteamController** ppOut);             // src: client.dll:0x94c190
void SteamAPI_Init_ISteamUGC(ISteamUGC** ppOut);                           // src: client.dll:0x94c1c0
void SteamAPI_Init_ISteamAppList(ISteamAppList** ppOut);                   // src: client.dll:0x94c1f0
void SteamAPI_Init_ISteamHTMLSurface(ISteamHTMLSurface** ppOut);           // src: client.dll:0x94c220
void SteamAPI_Init_ISteamInventory(ISteamInventory** ppOut);               // src: client.dll:0x94c250
void SteamAPI_Init_ISteamVideo(ISteamVideo** ppOut);                       // src: client.dll:0x94c280
void SteamAPI_Init_ISteamParentalSettings(ISteamParentalSettings** ppOut); // src: client.dll:0x94c2b0
void SteamAPI_Init_ISteamUnifiedMessages(ISteamUnifiedMessages** ppOut);   // src: client.dll:0x979660
