// src: Steamworks SDK steam_api_internal.h (STEAM_DEFINE_USER_INTERFACE_ACCESSOR, STEAM_DEFINE_GAMESERVER_INTERFACE_ACCESSOR,
//      STEAM_DEFINE_INTERFACE_ACCESSOR: the functions SteamInternal_Init_<accessor>); accessor and version names from the interface
//      headers. str: the version string of each function; imports of steam_api64.dll.
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include <stdint.h>

extern "C" {
__declspec(dllimport) int32_t SteamAPI_GetHSteamUser();
__declspec(dllimport) int32_t SteamGameServer_GetHSteamUser();
__declspec(dllimport) void* SteamInternal_FindOrCreateUserInterface(int32_t hSteamUser, const char* pszVersion);
__declspec(dllimport) void* SteamInternal_FindOrCreateGameServerInterface(int32_t hSteamUser, const char* pszVersion);
}

class ISteamAppList;
class ISteamApps;
class ISteamController;
class ISteamFriends;
class ISteamGameSearch;
class ISteamGameServer;
class ISteamGameServerStats;
class ISteamHTMLSurface;
class ISteamHTTP;
class ISteamInventory;
class ISteamMatchmaking;
class ISteamMatchmakingServers;
class ISteamMusic;
class ISteamMusicRemote;
class ISteamNetworking;
class ISteamParentalSettings;
class ISteamRemoteStorage;
class ISteamScreenshots;
class ISteamUGC;
class ISteamUser;
class ISteamUserStats;
class ISteamUtils;
class ISteamVideo;

#define STEAM_INTERFACE_INIT(type, name, expr) \
    void SteamInternal_Init_##name(type* p) { *p = (type)(expr); }
#define STEAM_USER_INTERFACE_INIT(type, name, version) \
    STEAM_INTERFACE_INIT(type, name, SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), version))
#define STEAM_GAMESERVER_INTERFACE_INIT(type, name, version) \
    STEAM_INTERFACE_INIT(type, name, SteamInternal_FindOrCreateGameServerInterface(SteamGameServer_GetHSteamUser(), version))

STEAM_USER_INTERFACE_INIT(ISteamUserStats*, SteamUserStats, "STEAMUSERSTATS_INTERFACE_VERSION012") // server.dll:0x952a0
STEAM_USER_INTERFACE_INIT(ISteamUser*, SteamUser, "SteamUser023") // server.dll:0x1a1f40
STEAM_INTERFACE_INIT(ISteamUtils*, SteamUtils, SteamInternal_FindOrCreateUserInterface(0, "SteamUtils010")) // server.dll:0x44dcc0
STEAM_USER_INTERFACE_INIT(ISteamFriends*, SteamFriends, "SteamFriends017") // server.dll:0x849150
STEAM_INTERFACE_INIT(ISteamUtils*, SteamGameServerUtils, SteamInternal_FindOrCreateGameServerInterface(0, "SteamUtils010")) // server.dll:0x849180
STEAM_USER_INTERFACE_INIT(ISteamMatchmaking*, SteamMatchmaking, "SteamMatchMaking009") // server.dll:0x8491b0
STEAM_USER_INTERFACE_INIT(ISteamMatchmakingServers*, SteamMatchmakingServers, "SteamMatchMakingServers002") // server.dll:0x8491e0
STEAM_USER_INTERFACE_INIT(ISteamGameSearch*, SteamGameSearch, "SteamMatchGameSearch001") // server.dll:0x849210
STEAM_USER_INTERFACE_INIT(ISteamRemoteStorage*, SteamRemoteStorage, "STEAMREMOTESTORAGE_INTERFACE_VERSION016") // server.dll:0x849240
STEAM_USER_INTERFACE_INIT(ISteamApps*, SteamApps, "STEAMAPPS_INTERFACE_VERSION008") // server.dll:0x849270
STEAM_USER_INTERFACE_INIT(ISteamNetworking*, SteamNetworking, "SteamNetworking006") // server.dll:0x8492a0
STEAM_GAMESERVER_INTERFACE_INIT(ISteamNetworking*, SteamGameServerNetworking, "SteamNetworking006") // server.dll:0x8492d0
STEAM_USER_INTERFACE_INIT(ISteamScreenshots*, SteamScreenshots, "STEAMSCREENSHOTS_INTERFACE_VERSION003") // server.dll:0x849300
STEAM_USER_INTERFACE_INIT(ISteamMusic*, SteamMusic, "STEAMMUSIC_INTERFACE_VERSION001") // server.dll:0x849330
STEAM_USER_INTERFACE_INIT(ISteamMusicRemote*, SteamMusicRemote, "STEAMMUSICREMOTE_INTERFACE_VERSION001") // server.dll:0x849360
STEAM_USER_INTERFACE_INIT(ISteamHTTP*, SteamHTTP, "STEAMHTTP_INTERFACE_VERSION003") // server.dll:0x849390
STEAM_GAMESERVER_INTERFACE_INIT(ISteamHTTP*, SteamGameServerHTTP, "STEAMHTTP_INTERFACE_VERSION003") // server.dll:0x8493c0
STEAM_USER_INTERFACE_INIT(ISteamController*, SteamController, "SteamController008") // server.dll:0x8493f0
STEAM_USER_INTERFACE_INIT(ISteamUGC*, SteamUGC, "STEAMUGC_INTERFACE_VERSION016") // server.dll:0x849420
STEAM_GAMESERVER_INTERFACE_INIT(ISteamUGC*, SteamGameServerUGC, "STEAMUGC_INTERFACE_VERSION016") // server.dll:0x849450
STEAM_USER_INTERFACE_INIT(ISteamAppList*, SteamAppList, "STEAMAPPLIST_INTERFACE_VERSION001") // server.dll:0x849480
STEAM_USER_INTERFACE_INIT(ISteamHTMLSurface*, SteamHTMLSurface, "STEAMHTMLSURFACE_INTERFACE_VERSION_005") // server.dll:0x8494b0
STEAM_USER_INTERFACE_INIT(ISteamInventory*, SteamInventory, "STEAMINVENTORY_INTERFACE_V003") // server.dll:0x8494e0
STEAM_GAMESERVER_INTERFACE_INIT(ISteamInventory*, SteamGameServerInventory, "STEAMINVENTORY_INTERFACE_V003") // server.dll:0x849510
STEAM_USER_INTERFACE_INIT(ISteamVideo*, SteamVideo, "STEAMVIDEO_INTERFACE_V002") // server.dll:0x849540
STEAM_USER_INTERFACE_INIT(ISteamParentalSettings*, SteamParentalSettings, "STEAMPARENTALSETTINGS_INTERFACE_VERSION001") // server.dll:0x849570
STEAM_GAMESERVER_INTERFACE_INIT(ISteamGameServer*, SteamGameServer, "SteamGameServer014") // server.dll:0x849860
STEAM_GAMESERVER_INTERFACE_INIT(ISteamGameServerStats*, SteamGameServerStats, "SteamGameServerStats001") // server.dll:0x849890
