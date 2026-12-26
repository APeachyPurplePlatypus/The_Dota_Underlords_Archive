#pragma once
// src: public Source 2 SDK public/iserver.h (INetworkServerService) + build 552 libengine2.dylib
//      CNetworkServerService (49 slots, RTTI verified) ("NetworkServerService_001").
//      Windows MSVC ABI verified on server.dll:0x1254600:
//        slot 22 (+0xb0): ~INetworkServerService() (1 MSVC slot vs 2 Itanium slots on macOS)
//        slot 23 (+0xb8): GetIGameServer() (0x84f6c9 returns CNetworkGameServerBase*)
//        slot 24 (+0xc0): IsActiveInGame() (0x84d653 returns bool)
//        slot 26 (+0xd0): StartupServer(...) (__PRETTY_FUNCTION__ anchor at macOS slot 27 -> Win slot 26)
//        slot 30 (+0xf0): IsServerRunning() (0x7fe733 returns bool)

#include <stdint.h>
#include "iengineservice.h"

class INetworkServerService : public IEngineService {
public:
    virtual ~INetworkServerService() = 0;                                                                     // slot 22 (+0xb0)
    virtual void* GetIGameServer() = 0;                                                                       // slot 23 (+0xb8)
    virtual bool IsActiveInGame() const = 0;                                                                  // slot 24 (+0xc0)
    virtual bool IsMultiplayer() const = 0;                                                                   // slot 25 (+0xc8)
    virtual void StartupServer(const void* pConfig, void* pWorldSession, const char* pszMap) = 0;             // slot 26 (+0xd0)
    virtual void SetGameSpawnGroupMgr(void* pMgr) = 0;                                                        // slot 27 (+0xd8)
    virtual void AddServerPrerequisites(const void* pConfig, const char* pszMap, void* pReg, bool bFlag) = 0; // slot 28 (+0xe0)
    virtual void SetServerSocket(int nSocket) = 0;                                                            // slot 29 (+0xe8)
    virtual bool IsServerRunning() const = 0;                                                                 // slot 30 (+0xf0)
    virtual void DisconnectGameNow(int nReason) = 0;                                                          // slot 31 (+0xf8)
    virtual void PrintSpawnGroupStatus() const = 0;                                                           // slot 32 (+0x100)
    virtual void NssSlot33() = 0;
    virtual void NssSlot34() = 0;
    virtual void* GetServerNetworkAddress(void* pOutAdr) = 0;                                                 // slot 35 (+0x118)
    virtual bool GameLoadFailed() const = 0;                                                                  // slot 36 (+0x120)
    virtual void SetGameLoadFailed(bool bFailed) = 0;                                                         // slot 37 (+0x128)
    virtual void SetGameLoadStarted() = 0;                                                                    // slot 38 (+0x130)
    virtual void* StartChangeLevel(const char* pszMap, const char* pszLandmark, void* pData) = 0;             // slot 39 (+0x138)
    virtual bool FinishChangeLevel() = 0;                                                                     // slot 40 (+0x140)
    virtual void NssSlot41() = 0;
    virtual void PreserveSteamID() = 0;                                                                       // slot 42 (+0x150)
    virtual uint32_t GetServerSerializersCRC() = 0;                                                           // slot 43 (+0x158)
    virtual void* GetServerSerializersMsg() = 0;                                                              // slot 44 (+0x160)
    virtual void SaveGameState(const char* pszName) = 0;                                                      // slot 45 (+0x168) // src: guess - macOS slot 47 save/restore
    virtual void* GetServerGameSession() = 0;                                                                 // slot 46 (+0x170) // src: guess - reads [m_pGameServer+0x458]
};

extern INetworkServerService* g_pNetworkServerService; // src: server.dll:0x1254600
