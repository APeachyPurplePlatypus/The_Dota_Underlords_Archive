// src: imp:steam_api64.dll!SteamInternal_ContextInit (server.dll:0x8498c0, Steamworks SDK CSteamGameServerAPIContext::Init)
#include <stdint.h>

extern "C" __declspec(dllimport) void** SteamInternal_ContextInit(void* pContextInitData);

extern uint8_t g_SteamCtxSlot0[];
extern uint8_t g_SteamCtxSlot1[];
extern uint8_t g_SteamCtxSlot2[];
extern uint8_t g_SteamCtxSlot3[];
extern uint8_t g_SteamCtxSlot4[];
extern uint8_t g_SteamCtxSlot5[];
extern uint8_t g_SteamCtxSlot6[];
extern uint8_t g_SteamCtxSlot7[];

class CSteamGameServerAPIContext {
public:
    void* m_pSteamClient;          // +0x00
    void* m_pSteamGameServer;      // +0x08
    void* m_pSteamUtils;           // +0x10
    void* m_pSteamNetworking;      // +0x18
    void* m_pSteamGameServerStats; // +0x20
    void* m_pSteamHTTP;            // +0x28
    void* m_pSteamInventory;       // +0x30
    void* m_pSteamUGC;             // +0x38

    bool Init();
};

bool CSteamGameServerAPIContext::Init() {
    m_pSteamClient = *SteamInternal_ContextInit(g_SteamCtxSlot0);
    if (!m_pSteamClient)
        return false;

    m_pSteamGameServer = *SteamInternal_ContextInit(g_SteamCtxSlot1);
    m_pSteamUtils = *SteamInternal_ContextInit(g_SteamCtxSlot2);
    m_pSteamNetworking = *SteamInternal_ContextInit(g_SteamCtxSlot3);
    m_pSteamGameServerStats = *SteamInternal_ContextInit(g_SteamCtxSlot4);
    m_pSteamHTTP = *SteamInternal_ContextInit(g_SteamCtxSlot5);
    m_pSteamInventory = *SteamInternal_ContextInit(g_SteamCtxSlot6);
    m_pSteamUGC = *SteamInternal_ContextInit(g_SteamCtxSlot7);

    if (!m_pSteamGameServer || !m_pSteamUtils || !m_pSteamNetworking ||
        !m_pSteamGameServerStats || !m_pSteamHTTP || !m_pSteamInventory || !m_pSteamUGC) {
        return false;
    }
    return true;
}
