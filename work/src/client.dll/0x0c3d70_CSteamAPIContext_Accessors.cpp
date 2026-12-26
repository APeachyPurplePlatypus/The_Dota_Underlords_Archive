// src: imp (steam_api64.dll!SteamAPI_GetHSteamUser, steam_api64.dll!SteamInternal_FindOrCreateUserInterface)
//      client.dll:0x0c3d70, 0x0c80c0, 0x0f5d90, 0x12ee60, 0x3145b0, 0x3145e0, 0x638df0,
//                 0x94c040, 0x94c070, 0x94c0a0, 0x94c0d0, 0x94c100, 0x94c130, 0x94c160,
//                 0x94c190, 0x94c1c0, 0x94c1f0, 0x94c220, 0x94c250, 0x94c280, 0x94c2b0, 0x979660
// Reconstructed Steamworks SDK SteamInternal_ContextInit user-interface callbacks.

#include "../../include/source2/client_steam_api_context.h"

void SteamAPI_Init_ISteamUser(ISteamUser** ppOut) {
    *ppOut = static_cast<ISteamUser*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "SteamUser023"));
}

void SteamAPI_Init_ISteamFriends(ISteamFriends** ppOut) {
    *ppOut = static_cast<ISteamFriends*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "SteamFriends017"));
}

void SteamAPI_Init_ISteamApps(ISteamApps** ppOut) {
    *ppOut = static_cast<ISteamApps*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMAPPS_INTERFACE_VERSION008"));
}

void SteamAPI_Init_ISteamHTTP(ISteamHTTP** ppOut) {
    *ppOut = static_cast<ISteamHTTP*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMHTTP_INTERFACE_VERSION003"));
}

void SteamAPI_Init_ISteamRemoteStorage(ISteamRemoteStorage** ppOut) {
    *ppOut = static_cast<ISteamRemoteStorage*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMREMOTESTORAGE_INTERFACE_VERSION016"));
}

void SteamAPI_Init_ISteamUserStats(ISteamUserStats** ppOut) {
    *ppOut = static_cast<ISteamUserStats*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMUSERSTATS_INTERFACE_VERSION012"));
}

void SteamAPI_Init_ISteamInput(ISteamInput** ppOut) {
    *ppOut = static_cast<ISteamInput*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "SteamInput006"));
}

void SteamAPI_Init_ISteamMatchmaking(ISteamMatchmaking** ppOut) {
    *ppOut = static_cast<ISteamMatchmaking*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "SteamMatchMaking009"));
}

void SteamAPI_Init_ISteamMatchmakingServers(ISteamMatchmakingServers** ppOut) {
    *ppOut = static_cast<ISteamMatchmakingServers*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "SteamMatchMakingServers002"));
}

void SteamAPI_Init_ISteamGameSearch(ISteamGameSearch** ppOut) {
    *ppOut = static_cast<ISteamGameSearch*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "SteamMatchGameSearch001"));
}

void SteamAPI_Init_ISteamNetworking(ISteamNetworking** ppOut) {
    *ppOut = static_cast<ISteamNetworking*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "SteamNetworking006"));
}

void SteamAPI_Init_ISteamScreenshots(ISteamScreenshots** ppOut) {
    *ppOut = static_cast<ISteamScreenshots*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMSCREENSHOTS_INTERFACE_VERSION003"));
}

void SteamAPI_Init_ISteamMusic(ISteamMusic** ppOut) {
    *ppOut = static_cast<ISteamMusic*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMMUSIC_INTERFACE_VERSION001"));
}

void SteamAPI_Init_ISteamMusicRemote(ISteamMusicRemote** ppOut) {
    *ppOut = static_cast<ISteamMusicRemote*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMMUSICREMOTE_INTERFACE_VERSION001"));
}

void SteamAPI_Init_ISteamController(ISteamController** ppOut) {
    *ppOut = static_cast<ISteamController*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "SteamController008"));
}

void SteamAPI_Init_ISteamUGC(ISteamUGC** ppOut) {
    *ppOut = static_cast<ISteamUGC*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMUGC_INTERFACE_VERSION016"));
}

void SteamAPI_Init_ISteamAppList(ISteamAppList** ppOut) {
    *ppOut = static_cast<ISteamAppList*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMAPPLIST_INTERFACE_VERSION001"));
}

void SteamAPI_Init_ISteamHTMLSurface(ISteamHTMLSurface** ppOut) {
    *ppOut = static_cast<ISteamHTMLSurface*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMHTMLSURFACE_INTERFACE_VERSION_005"));
}

void SteamAPI_Init_ISteamInventory(ISteamInventory** ppOut) {
    *ppOut = static_cast<ISteamInventory*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMINVENTORY_INTERFACE_V003"));
}

void SteamAPI_Init_ISteamVideo(ISteamVideo** ppOut) {
    *ppOut = static_cast<ISteamVideo*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMVIDEO_INTERFACE_V002"));
}

void SteamAPI_Init_ISteamParentalSettings(ISteamParentalSettings** ppOut) {
    *ppOut = static_cast<ISteamParentalSettings*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMPARENTALSETTINGS_INTERFACE_VERSION001"));
}

void SteamAPI_Init_ISteamUnifiedMessages(ISteamUnifiedMessages** ppOut) {
    *ppOut = static_cast<ISteamUnifiedMessages*>(SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), "STEAMUNIFIEDMESSAGES_INTERFACE_VERSION001"));
}
