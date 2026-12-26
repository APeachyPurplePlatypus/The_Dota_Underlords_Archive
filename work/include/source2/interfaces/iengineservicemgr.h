#pragma once
// src: build 552 libengine2.dylib CEngineServiceMgr (52 slots, RTTI verified) + public Source 2 SDK
//      public/engine/IEngineService.h ("EngineServiceMgr001").
//      __PRETTY_FUNCTION__ anchors verified in libengine2.dylib:
//        slot 11 (+0x58): void CEngineServiceMgr::RegisterEngineService(const char*, IEngineService*)
//        slot 13 (+0x68): void CEngineServiceMgr::RegisterLoopMode(const char*, ILoopModeFactory*, void**)
//        slot 15 (+0x78): void CEngineServiceMgr::SwitchToLoop(const char*, KeyValues*, uint32, const char*, bool)
//      Binary body anchors verified in libengine2.dylib + client.dll:0x111bed8:
//        slot 18 (+0x90): GetEngineWindow()
//        slot 19 (+0x98): GetEngineSwapChain()
//        slot 21 (+0xa8): GetEngineDeviceInfo()
//        slot 24 (+0xc0): GetEngineSwapChainSize(int* w, int* h)
//        slot 26 (+0xd0): IsLoopSwitchRequested()

#include <stddef.h>
#include <stdint.h>
#include "iapp_system.h"

class IDebugVisualizerMgr;
class IEngineService;
class ILoopModeFactory;
class KeyValues;
class ISwitchLoopModeStatusNotify;
class IAddonListChangeNotify;
struct RenderDeviceInfo_t;

class IEngineServiceMgr : public IAppSystem {
public:
    virtual void RegisterEngineService(const char* pszServiceName, IEngineService* pService) = 0;                                 // slot 11 (+0x58)
    virtual void UnregisterEngineService(const char* pszServiceName, IEngineService* pService) = 0;                               // slot 12 (+0x60)
    virtual void RegisterLoopMode(const char* pszLoopModeName, ILoopModeFactory* pFactory, void** ppGlobal) = 0;                  // slot 13 (+0x68)
    virtual void UnregisterLoopMode(const char* pszLoopModeName, ILoopModeFactory* pFactory, void** ppGlobal) = 0;                // slot 14 (+0x70)
    virtual void SwitchToLoop(const char* pszLoopModeName, KeyValues* pkvOptions, uint32_t nId, const char* pszAddon, bool bUnk) = 0; // slot 15 (+0x78)
    virtual const char* GetActiveLoopName() const = 0;                                                                            // slot 16 (+0x80)
    virtual IEngineService* FindService(const char* pszServiceName) = 0;                                                          // slot 17 (+0x88)
    virtual void* GetEngineWindow() const = 0;                                                                                    // slot 18 (+0x90)
    virtual void* GetEngineSwapChain() const = 0;                                                                                 // slot 19 (+0x98)
    virtual void* GetEngineInputContext() const = 0;                                                                              // slot 20 (+0xa0)
    virtual void* GetEngineDeviceInfo() const = 0;                                                                                // slot 21 (+0xa8)
    virtual int GetEngineDeviceWidth() const = 0;                                                                                 // slot 22 (+0xb0)
    virtual int GetEngineDeviceHeight() const = 0;                                                                                // slot 23 (+0xb8)
    virtual void GetEngineSwapChainSize(int* pWidth, int* pHeight) const = 0;                                                     // slot 24 (+0xc0)
    virtual bool IsLoopSwitchQueued() const = 0;                                                                                  // slot 25 (+0xc8)
    virtual bool IsLoopSwitchRequested() const = 0;                                                                               // slot 26 (+0xd0)
    // The Windows build has one slot more than build 552 for Mac somewhere in 25..27: client.dll calls GetEventDispatcher at
    // +0xe0 (0x807a2e), GetDebugVisualizerMgr at +0xe8 (0x6d9769), GetAddonCount / GetAddon at +0x130 / +0x138 (0x93762f, 0x93764c).
    virtual void Slot27() = 0;
    virtual void* GetEventDispatcher() = 0;                                                                                       // slot 28 (+0xe0)
    virtual IDebugVisualizerMgr* GetDebugVisualizerMgr() = 0;                                                                                    // slot 29 (+0xe8)
    virtual int GetActiveLoopClientServerMode() const = 0;                                                                        // slot 30 (+0xf0)
    virtual void PrintStatus() = 0;                                                                                               // slot 31 (+0xf8)
    virtual void* GetActiveLoop() = 0;                                                                                            // slot 32 (+0x100)
    virtual bool IsLoadingLevel() const = 0;                                                                                      // slot 33 (+0x108)
    virtual bool IsInGameLoop() const = 0;                                                                                        // slot 34 (+0x110)
    virtual void OnFrameRenderingFinished(bool bUnk, const void* pEventClientOutput) = 0;                                         // slot 35 (+0x118)
    virtual void ChangeVideoMode(RenderDeviceInfo_t& info) = 0;                                                                   // slot 36 (+0x120)
    virtual void GetVideoModeChange() = 0;                                                                                        // slot 37 (+0x128)
    virtual int GetAddonCount() const = 0;                                                                                        // slot 38 (+0x130)
    virtual const char* GetAddon(int nIndex) const = 0;                                                                           // slot 39 (+0x138)
    virtual bool IsAddonMounted(const char* pszAddon) const = 0;                                                                  // slot 40 (+0x140)
    virtual const char* GetAddonsString() const = 0;                                                                              // slot 41 (+0x148)
    virtual void InstallSwitchLoopModeStatusNotify(ISwitchLoopModeStatusNotify* pNotify) = 0;                                     // slot 42 (+0x150)
    virtual void UninstallSwitchLoopModeStatusNotify(ISwitchLoopModeStatusNotify* pNotify) = 0;                                   // slot 43 (+0x158)
    virtual void InstallAddonListChangeNotify(IAddonListChangeNotify* pNotify) = 0;                                               // slot 44 (+0x160)
    virtual void UninstallAddonListChangeNotify(IAddonListChangeNotify* pNotify) = 0;                                             // slot 45 (+0x168)
};

extern IEngineServiceMgr* g_pEngineServiceMgr; // src: client.dll:0x111bed8
