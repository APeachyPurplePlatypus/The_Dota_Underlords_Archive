#pragma once
// src: public Source 2 appframework/IAppSystem.h: the 11 IAppSystem slots, in the order the 70-slot CSource2Server
//      vtable (server.dll RTTI 0xf2bcd0, server_gameinterface.h) and IDACGameManager (server_gamemodes.h) show.
// Owner: i9c (2026-11-28). NOTE: game_configuration.h and a few worker headers define one-slot IAppSystem stand-ins;
// do not include this file together with them in one TU.
#include "../appsysteminfo.h"

typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);

class IAppSystem {
public:
    virtual bool Connect(CreateInterfaceFn factory) = 0;        // slot 0
    virtual void Disconnect() = 0;                              // slot 1
    virtual void* QueryInterface(const char* pInterfaceName) = 0; // slot 2
    virtual int Init() = 0;                                     // slot 3 (InitReturnVal_t)
    virtual void Shutdown() = 0;                                // slot 4
    virtual void PreShutdown() = 0;                             // slot 5
    virtual const AppSystemInfo_t* GetDependencies() = 0;       // slot 6
    virtual int GetTier() = 0;                                  // slot 7 (AppSystemTier_t)
    virtual void Reconnect(CreateInterfaceFn factory, const char* pInterfaceName) = 0; // slot 8
    virtual bool IsSingleton() = 0;                             // slot 9
    virtual int GetBuildType() = 0;                             // slot 10 (BuildType_t)
};
