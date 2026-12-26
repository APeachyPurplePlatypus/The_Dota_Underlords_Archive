// src: imp:steam_api64.dll!SteamInternal_ContextInit (client.dll:0x94c2e0, Steamworks SDK CSteamAPIContext::Init),
//      sibling accessors in work/include/source2/client_steam_api_context.h.

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) void** SteamInternal_ContextInit(void* pContextInitData);

extern uint8_t g_SteamCtxClient[];
extern uint8_t g_SteamCtxUser[];
extern uint8_t g_SteamCtxFriends[];
extern uint8_t g_SteamCtxUtils[];
extern uint8_t g_SteamCtxMatchmaking[];
extern uint8_t g_SteamCtxGameSearch[];
extern uint8_t g_SteamCtxMatchmakingServers[];
extern uint8_t g_SteamCtxUserStats[];
extern uint8_t g_SteamCtxApps[];
extern uint8_t g_SteamCtxNetworking[];
extern uint8_t g_SteamCtxRemoteStorage[];
extern uint8_t g_SteamCtxScreenshots[];
extern uint8_t g_SteamCtxHTTP[];
extern uint8_t g_SteamCtxController[];
extern uint8_t g_SteamCtxUGC[];
extern uint8_t g_SteamCtxAppList[];
extern uint8_t g_SteamCtxMusic[];
extern uint8_t g_SteamCtxMusicRemote[];
extern uint8_t g_SteamCtxHTMLSurface[];
extern uint8_t g_SteamCtxInventory[];
extern uint8_t g_SteamCtxVideo[];
extern uint8_t g_SteamCtxParentalSettings[];

class CSteamAPIContext {
public:
    void* m_pSteamClient;             // +0x00
    void* m_pSteamUser;               // +0x08
    void* m_pSteamFriends;            // +0x10
    void* m_pSteamUtils;              // +0x18
    void* m_pSteamMatchmaking;        // +0x20
    void* m_pSteamGameSearch;         // +0x28
    void* m_pSteamUserStats;          // +0x30
    void* m_pSteamApps;               // +0x38
    void* m_pSteamMatchmakingServers; // +0x40
    void* m_pSteamNetworking;         // +0x48
    void* m_pSteamRemoteStorage;      // +0x50
    void* m_pSteamScreenshots;        // +0x58
    void* m_pSteamHTTP;               // +0x60
    void* m_pController;              // +0x68
    void* m_pSteamUGC;                // +0x70
    void* m_pSteamAppList;            // +0x78
    void* m_pSteamMusic;              // +0x80
    void* m_pSteamMusicRemote;        // +0x88
    void* m_pSteamHTMLSurface;        // +0x90
    void* m_pSteamInventory;          // +0x98
    void* m_pSteamVideo;              // +0xa0
    void* m_pSteamParentalSettings;   // +0xa8

    bool Init();
};

bool CSteamAPIContext::Init() {
    m_pSteamClient = *SteamInternal_ContextInit(g_SteamCtxClient);
    if (!m_pSteamClient) {
        return false;
    }

    m_pSteamUser = *SteamInternal_ContextInit(g_SteamCtxUser);
    if (!m_pSteamUser) {
        return false;
    }

    m_pSteamFriends = *SteamInternal_ContextInit(g_SteamCtxFriends);
    if (!m_pSteamFriends) {
        return false;
    }

    m_pSteamUtils = *SteamInternal_ContextInit(g_SteamCtxUtils);
    if (!m_pSteamUtils) {
        return false;
    }

    m_pSteamMatchmaking = *SteamInternal_ContextInit(g_SteamCtxMatchmaking);
    if (!m_pSteamMatchmaking) {
        return false;
    }

    m_pSteamGameSearch = *SteamInternal_ContextInit(g_SteamCtxGameSearch);
    if (!m_pSteamGameSearch) {
        return false;
    }

    m_pSteamMatchmakingServers = *SteamInternal_ContextInit(g_SteamCtxMatchmakingServers);
    if (!m_pSteamMatchmakingServers) {
        return false;
    }

    m_pSteamUserStats = *SteamInternal_ContextInit(g_SteamCtxUserStats);
    if (!m_pSteamUserStats) {
        return false;
    }

    m_pSteamApps = *SteamInternal_ContextInit(g_SteamCtxApps);
    if (!m_pSteamApps) {
        return false;
    }

    m_pSteamNetworking = *SteamInternal_ContextInit(g_SteamCtxNetworking);
    if (!m_pSteamNetworking) {
        return false;
    }

    m_pSteamRemoteStorage = *SteamInternal_ContextInit(g_SteamCtxRemoteStorage);
    if (!m_pSteamRemoteStorage) {
        return false;
    }

    m_pSteamScreenshots = *SteamInternal_ContextInit(g_SteamCtxScreenshots);
    if (!m_pSteamScreenshots) {
        return false;
    }

    m_pSteamHTTP = *SteamInternal_ContextInit(g_SteamCtxHTTP);
    if (!m_pSteamHTTP) {
        return false;
    }

    m_pController = *SteamInternal_ContextInit(g_SteamCtxController);
    if (!m_pController) {
        return false;
    }

    m_pSteamUGC = *SteamInternal_ContextInit(g_SteamCtxUGC);
    if (!m_pSteamUGC) {
        return false;
    }

    m_pSteamAppList = *SteamInternal_ContextInit(g_SteamCtxAppList);
    if (!m_pSteamAppList) {
        return false;
    }

    m_pSteamMusic = *SteamInternal_ContextInit(g_SteamCtxMusic);
    if (!m_pSteamMusic) {
        return false;
    }

    m_pSteamMusicRemote = *SteamInternal_ContextInit(g_SteamCtxMusicRemote);
    if (!m_pSteamMusicRemote) {
        return false;
    }

    m_pSteamHTMLSurface = *SteamInternal_ContextInit(g_SteamCtxHTMLSurface);
    if (!m_pSteamHTMLSurface) {
        return false;
    }

    m_pSteamInventory = *SteamInternal_ContextInit(g_SteamCtxInventory);
    if (!m_pSteamInventory) {
        return false;
    }

    m_pSteamVideo = *SteamInternal_ContextInit(g_SteamCtxVideo);
    if (!m_pSteamVideo) {
        return false;
    }

    m_pSteamParentalSettings = *SteamInternal_ContextInit(g_SteamCtxParentalSettings);
    if (!m_pSteamParentalSettings) {
        return false;
    }

    return true;
}
