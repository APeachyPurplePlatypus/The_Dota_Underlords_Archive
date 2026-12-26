#pragma once
// src: public Source 2 SDK public/engine/IEngineService.h + build 552 libengine2.dylib
//      (CInputService, CRenderService, CNetworkServerService).
//      Windows MSVC ABI: IAppSystem occupies slots 0..10, IEngineService slots 11..21,
//      and derived service virtual destructors occupy a single slot 22 (+0xb0) on Windows
//      (verified on server.dll:0x1254600 slot 23 GetIGameServer and client.dll:0x111bf38 slot 43 RegisterInputValue).

#include <stdint.h>
#include "iapp_system.h"

class IEngineService : public IAppSystem {
public:
    virtual void* GetServiceDependencies() = 0;                                         // slot 11 (+0x58)
    virtual const char* GetName() const = 0;                                            // slot 12 (+0x60)
    virtual bool ShouldActivate(const char* pszName) = 0;                               // slot 13 (+0x68)
    virtual void OnLoopActivate(const void* pLoopState, void* pEventDispatcher) = 0;    // slot 14 (+0x70)
    virtual void OnLoopDeactivate(const void* pLoopState, void* pEventDispatcher) = 0;  // slot 15 (+0x78)
    virtual bool IsActive() const = 0;                                                  // slot 16 (+0x80)
    virtual void SetActive(bool bActive) = 0;                                           // slot 17 (+0x88)
    virtual void SetName(const char* pszName) = 0;                                      // slot 18 (+0x90)
    virtual void RegisterEventMap(void* pEventDispatcher, int nRegType) = 0;            // slot 19 (+0x98)
    virtual uint16_t GetServiceIndex() = 0;                                             // slot 20 (+0xa0)
    virtual void SetServiceIndex(uint16_t nIndex) = 0;                                  // slot 21 (+0xa8)
};
