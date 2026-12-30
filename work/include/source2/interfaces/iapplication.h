#pragma once
// src: build 552 libengine2.dylib CTier1Application (61 slots, RTTI verified) ("VApplication001").
//      Binary anchors verified in libengine2.dylib + client.dll:0x111bb40 + server.dll:0x1254240:
//        slot 13 (+0x68): delegates to [this+8] -> 0x31cf60
//        slot 18 (+0x90): delegates to [this+8] -> 0x31f870 (15 blocked client fns / 24.8 KB)
//        slot 20 (+0xa0): delegates to [this+8] -> 0x31d230
//        slot 23 (+0xb8): returns bool [app+0x129]
//        slot 24 (+0xc0): returns bool [app+0x128] (58 blocked client+server fns / 91.2 KB)
//        slot 25 (+0xc8): returns bool [app+0x12a]
//        slot 26 (+0xd0): returns const char* [app+0x150] (or "")
//        slot 30 (+0xf0): returns const char* [app+0x160] (or nullptr if empty)

#include <stdint.h>

#include "iapp_system.h"

class IApplication : public IAppSystem {
public:
    virtual void AppSlot11() = 0;
    virtual void AppSlot12() = 0;
    virtual void* AddSystem(const char* pszDllName, const char* pszInterfaceName) = 0; // slot 13 (+0x68) // src: client.dll:0x64db38 ("p4lib", "VP4003"); delegates to [this+8]
    virtual void AppSlot14() = 0;
    virtual void AppSlot15() = 0;
    virtual void AppSlot16() = 0;
    virtual void AppSlot17() = 0;
    virtual void* GetAppSystemInterface() = 0;          // slot 18 (+0x90) // src: guess - delegates to [this+8]
    virtual void AppSlot19() = 0;
    virtual void ShutdownAppSystems() = 0;              // slot 20 (+0xa0) // src: guess - delegates to [this+8]
    virtual void AppSlot21() = 0;
    virtual bool IsInToolsMode() const = 0;             // slot 22 (+0xb0) // src: guess - client.dll:0x6d2cab, 0x6d2d9a read "-tools_sun_shadow_size" only when it is true
    virtual bool IsAppFlag129Set() const = 0;           // slot 23 (+0xb8) // src: guess - returns [app+0x129]
    virtual bool IsAppInToolsOrConsoleMode() const = 0; // slot 24 (+0xc0) // src: guess - returns [app+0x128] (client:0x8a990b, server:0x85c74f)
    virtual bool IsAppFlag12ASet() const = 0;           // slot 25 (+0xc8) // src: guess - returns [app+0x12a]
    virtual const char* GetAppName() const = 0;         // slot 26 (+0xd0) // src: guess - returns [app+0x150] or ""
    virtual void AppSlot27() = 0;
    virtual void AppSlot28() = 0;
    virtual void AppSlot29() = 0;
    virtual const char* GetAppModDirectory() const = 0; // slot 30 (+0xf0) // src: guess - returns [app+0x160] or nullptr
    virtual void AppSlot31() = 0;
    virtual void AppSlot32() = 0;
    virtual int32_t GetRunMode() = 0;                   // slot 33 (+0x108) // src: guess - compared with 2 at client.dll:0x2b5cc4 (name as in client.dll:0x699640)
};

extern IApplication* g_pApplication; // src: client.dll:0x111bb40, server.dll:0x1254240
