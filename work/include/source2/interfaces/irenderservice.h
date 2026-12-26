#pragma once
// src: build 552 libengine2.dylib CRenderService (38 slots, RTTI verified) ("RenderService_001")
//      + Windows call-site verification on client.dll:0x111bf18:
//        slot 27 (+0xd8): GetRenderWidth() (reads int32 at +0x308)
//        slot 28 (+0xe0): GetRenderHeight() (reads int32 at +0x30c; client.dll:0x67b3b0)
//        slot 30 (+0xf0): BeginRenderFrame(int, int) (client.dll:0x26f604 returns bool)
//        slot 32 (+0x100): IsBuildingCubemaps() (macOS slot 33 "-buildcubemaps" -> Win slot 32)

#include <stdint.h>
#include "iengineservice.h"

class IRenderService : public IEngineService {
public:
    virtual ~IRenderService() = 0;                         // slot 22 (+0xb0)
    virtual void RndSvcSlot23() = 0;
    virtual void RndSvcSlot24() = 0;
    virtual void RndSvcSlot25() = 0;
    virtual void RndSvcSlot26() = 0;
    virtual int GetRenderWidth() const = 0;                // slot 27 (+0xd8) // src: guess - reads [this+0x308]
    virtual int GetRenderHeight() const = 0;               // slot 28 (+0xe0) // src: guess - reads [this+0x30c]
    virtual class ISceneWorld* GetDefaultSceneWorld() const = 0; // slot 29 (+0xe8) // src: guess - client.dll:0x28c0d7, 0x849ddc, 0x89e937 hand the result to the scene system as its world
    virtual bool BeginRenderFrame(int a, int b) = 0;       // slot 30 (+0xf0) // src: guess - client.dll:0x26f604
    virtual void RndSvcSlot31() = 0;
    virtual bool IsBuildingCubemaps() const = 0;           // slot 32 (+0x100) // src: guess - "-buildcubemaps"
};

extern IRenderService* g_pRenderService; // src: client.dll:0x111bf18
