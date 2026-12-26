#pragma once
// src: build 552 libworldrenderer.dylib CWorldRendererMgr (58 slots, RTTI verified) ("WorldRendererMgr001")
//      + Windows call-site verification on client.dll:0x111bdd8:
//        slot 12 (+0x60): GetWorldByIndex(int) (bounds-checks against [this+0x90])
//        slot 13 (+0x68): GetPrimaryWorld() (calls internal getter)
//        slot 14 (+0x70): GetWorldCount() (returns int32 [this+0x90])
//        slot 17 (+0x88): GetWorldScene(int) (returns [this+0x98][i]+0x30)
//        slot 55 (+0x1b8): IsWorldRendererAvailable() (returns true, client.dll:0x75e142)
//        slot 56 (+0x1c0): IsWorldLoaded(int) (returns true, client.dll:0x98890f)

#include <stdint.h>
#include "iapp_system.h"

class ISceneWorld;
class Vector;

class IWorldRendererMgr : public IAppSystem {
public:
    virtual void WrSlot11() = 0;
    virtual void* GetWorldByIndex(int nIndex) = 0;                                           // slot 12 (+0x60) // src: guess - bounds-checks [this+0x90]
    virtual void* GetPrimaryWorld() = 0;                                                     // slot 13 (+0x68) // src: guess - 0-arg world getter
    virtual int GetWorldCount() const = 0;                                                   // slot 14 (+0x70) // src: guess - returns [this+0x90]
    virtual void WrSlot15() = 0;
    virtual void WrSlot16() = 0;
    virtual void* GetWorldScene(int nIndex) = 0;                                             // slot 17 (+0x88) // src: guess - returns [this+0x98][i]+0x30
    virtual void WrSlot18() = 0;
    virtual void* CreateWorld(const char* pszName, void* pParams) = 0;                       // slot 19 (+0x98) // src: guess - 2-arg
    virtual void WrSlot20() = 0;
    virtual void RenderWorldViews(void* a, void* b, void* c, float f0, float f1, float f2, void* d, void* e) = 0; // slot 21 (+0xa8) // src: guess
    virtual void WrSlot22() = 0;
    virtual void UpdateWorldVisibility(void* a, void* b, void* c) = 0;                       // slot 23 (+0xb8) // src: guess - 3-arg
    virtual void WrSlot24() = 0;
    virtual void WrSlot25() = 0;
    virtual void WrSlot26() = 0;
    virtual void WrSlot27() = 0;
    virtual void WrSlot28() = 0;
    virtual void WrSlot29() = 0;
    virtual void WrSlot30() = 0;
    virtual void WrSlot31() = 0;
    virtual void WrSlot32() = 0;
    virtual void WrSlot33() = 0;
    virtual void WrSlot34() = 0;
    virtual void WrSlot35() = 0;
    virtual void WrSlot36() = 0;
    virtual void WrSlot37() = 0;
    virtual void WrSlot38() = 0;
    virtual void WrSlot39() = 0;
    virtual void WrSlot40() = 0;
    virtual void WrSlot41() = 0;
    virtual void WrSlot42() = 0;
    virtual void WrSlot43() = 0;
    virtual void WrSlot44() = 0;
    virtual void WrSlot45() = 0;
    virtual void WrSlot46() = 0;
    virtual void WrSlot47() = 0;
    virtual void WrSlot48() = 0;
    virtual void WrSlot49() = 0;
    virtual void AddLine(const void* pStart, const void* pEnd, float flRadius, void* pExtra, float flDuration, bool bNoDepth) = 0; // slot 50 (+0x190), guess: name. src: client.dll:0x86ee90
    // slots 51 and 52, guess: the names. The wind entity passes the wind of its world here (client.dll:0x8c0d2f, 0x8c0dd1).
    virtual void SetWorldWind(ISceneWorld* pWorld, const Vector& vecDirection, float flSpeed, float flTime, bool bUnknown) = 0; // slot 51 (+0x198)
    virtual void ClearWorldWind(ISceneWorld* pWorld) = 0;                                    // slot 52 (+0x1a0)
    virtual void DrawWorldDebugOverlay(void* a, void* b, void* c, void* d) = 0;              // slot 53 (+0x1a8) // src: guess - "%f %f %f"
    virtual void WrSlot54() = 0;
    virtual bool IsWorldRendererAvailable() const = 0;                                       // slot 55 (+0x1b8) // src: guess - client.dll:0x75e142 returns bool
    virtual bool IsWorldLoaded(int nWorldId) const = 0;                                      // slot 56 (+0x1c0) // src: guess - client.dll:0x98890f returns bool
};

extern IWorldRendererMgr* g_pWorldRendererMgr; // src: client.dll:0x111bdd8
