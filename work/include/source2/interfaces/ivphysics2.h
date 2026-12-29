#pragma once
// src: build 552 libvphysics2.dylib CVPhysics2Interface (105 slots, RTTI verified)
//      ("VPhysics2_Interface_001") + live Windows call-site verification on
//      server.dll:0x1254548 (77.8 KB) and client.dll:0x111be48 (70.3 KB).
//      IAppSystem base (slots 0..10), zero virtual destructor shift (Win slot == macOS slot).

#include <stdint.h>
#include "iapp_system.h"

struct surfacedata_t;

// The surface property table (public Source SDK vphysics_interface.h IPhysicsSurfaceProps). guess: names
class IPhysicsSurfaceProperties {
public:
    virtual void Slot0() = 0;
    virtual surfacedata_t* GetSurfaceData(uint32_t nNameHash, int nUnk) = 0; // slot 1 (+0x08): the token of "ladder", "wade", "water"; 0
};

class IVPhysics2 : public IAppSystem {
public:
    virtual void VpSlot11() = 0;
    virtual void* CreatePhysicsWorld(int nType) = 0;                                                                // slot 12 (+0x60) // src: guess - server.dll:0x3f7dbd
    virtual void DestroyPhysicsWorld(void* pWorld) = 0;                                                             // slot 13 (+0x68) // src: guess - server.dll:0x3f6d92
    virtual void VpSlot14() = 0;
    virtual void VpSlot15() = 0;
    virtual void SetPhysicsWorldTimeScale(void* pWorld, float flScale) = 0;                                         // slot 16 (+0x80) // src: guess - server.dll:0x3ffafd
    // server.dll:0x7eb5b0 and 0x7eb7e5 look surface data up by name hash in the result; guess: name (public Source SDK physprops).
    virtual IPhysicsSurfaceProperties* GetSurfaceProperties() = 0;                                                  // slot 17 (+0x88)
    virtual void* GetActivePhysicsWorld() = 0;                                                                      // slot 18 (+0x90) // src: guess - server.dll:0xad2c3 returns ptr
    virtual void VpSlot19() = 0;
    virtual void* CreatePhysicsSurfaceProperties() = 0;                                                             // slot 20 (+0xa0) // src: guess - libvphysics2.dylib
    virtual void UpdatePhysicsObjectMotion(void* pObj, void* pArg2, float flArg) = 0;                               // slot 21 (+0xa8) // src: guess - server.dll:0x752dd2
    virtual void BeginPhysicsQuery(void* pQuery, void* pArg2 = nullptr, float flArg = 0.0f) = 0;                    // slot 22 (+0xb0) // src: guess - server.dll:0x753022
    virtual void VpSlot23() = 0;
    virtual void EndPhysicsQuery(void* pQuery) = 0;                                                                 // slot 24 (+0xc0) // src: guess - server.dll:0x753124
    virtual void VpSlot25() = 0;
    virtual void StepPhysicsSubstep(void* a, void* b, void* c, void* d, float f0, float f1) = 0;                    // slot 26 (+0xd0) // src: guess - libvphysics2.dylib
    virtual void TracePhysicsSweep(void* pOut, void* pArg2, void* pArg3, void* pArg4, void* pArg5) = 0;             // slot 27 (+0xd8) // src: guess - server.dll:0x752e2b
    virtual void VpSlot28() = 0;
    virtual void* CreatePhysicsAggregate(void* pArg1, void* pArg2, void* pArg3, void* pArg4 = nullptr, void* pArg5 = nullptr) = 0; // slot 29 (+0xe8) // src: guess - server.dll:0xad4c2
    virtual void VpSlot30() = 0;
    virtual void VpSlot31() = 0;
    virtual void VpSlot32() = 0;
    virtual void VpSlot33() = 0;
    virtual void VpSlot34() = 0;
    virtual void DestroyPhysicsHull(void* pHull) = 0;                                                               // slot 35 (+0x118) // src: guess - server.dll:0xbcbb65, 0x78d385
    virtual void BindPhysicsHull(void* pHull, void* pArg2 = nullptr) = 0;                                           // slot 36 (+0x120) // src: guess - server.dll:0xbccceb
    virtual void VpSlot37() = 0;
    virtual void VpSlot38() = 0;
    virtual void VpSlot39() = 0;
    virtual void DestroyPhysicsMesh(void* pMesh) = 0;                                                               // slot 40 (+0x140) // src: guess - server.dll:0xbcbba5
    virtual void BindPhysicsMesh(void* pMesh, void* pArg2 = nullptr) = 0;                                           // slot 41 (+0x148) // src: guess - server.dll:0xbcceab
    virtual void VpSlot42() = 0;
    virtual void VpSlot43() = 0;
    virtual void VpSlot44() = 0;
    virtual struct PhysicsStepTimes_t* GetStepTimes() = 0; // slot 45 (+0x168) guess: name; the constructor of CPhysicsGameSystem
                                                           // (server.dll:0x3f6136, client.dll:0x2b66bd) stores the result as m_pStepTimes
    virtual void VpSlot46() = 0;
    virtual void VpSlot47() = 0;
    virtual void VpSlot48() = 0;
    virtual void VpSlot49() = 0;
    virtual void VpSlot50() = 0;
    virtual void VpSlot51() = 0;
    virtual void VpSlot52() = 0;
    virtual void VpSlot53() = 0;
    virtual void VpSlot54() = 0;
    virtual void VpSlot55() = 0;
    virtual bool QueryPhysicsCollision(void* pArg1, void* pOut) = 0;                                                // slot 56 (+0x1c0) // src: guess - server.dll:0x6f6fa6 returns bool
    virtual void DrawPhysicsDebugOverlays() = 0;                                                                    // slot 57 (+0x1c8) // src: guess - server.dll:0x3f75de vphys2_debug.cpp
    virtual void VpSlot58() = 0;
    virtual void VpSlot59() = 0;
    // guess: name and meaning (a swept test of two point sets; positive result = no contact, server.dll:0xbb7a1e)
    virtual float CastConvexPoints(const class Vector* pSweep, const class Vector* pPoints, int nPoints, const struct matrix3x4_t* pTransform,
                                   const void* pOtherPoints, int nOtherPoints) = 0;                                 // slot 60 (+0x1e0) // src: server.dll:0xbb7a0c, 0x88d042
    virtual void VpSlot61() = 0;
    virtual void VpSlot62() = 0;
    // slot 63 (+0x1f8): the 64-bit layer set of a named interaction layer, 0 = unknown name (warning "invalid interact-as attribute %s").
    // src: server.dll:0x7fae46, 0x7faef4, 0x80547a, 0x805508, 0x805595. guess: name
    virtual uint64_t GetInteractionLayerByName(const char* pszName) = 0;
    virtual void VpSlot64() = 0;
    virtual void VpSlot65() = 0;
    virtual void VpSlot66() = 0;
    virtual void VpSlot67() = 0;
    virtual void VpSlot68() = 0;
    virtual void VpSlot69() = 0;
    virtual void VpSlot70() = 0;
    virtual void VpSlot71() = 0;
    virtual void VpSlot72() = 0;
    virtual void VpSlot73() = 0;
    virtual void VpSlot74() = 0;
    virtual void VpSlot75() = 0;
    virtual void VpSlot76() = 0;
    virtual void VpSlot77() = 0;
    virtual void VpSlot78() = 0;
    virtual void VpSlot79() = 0;
    virtual void VpSlot80() = 0;
    virtual void VpSlot81() = 0;
    virtual void VpSlot82() = 0;
    virtual void VpSlot83() = 0;
    virtual void UpdatePhysicsWorldTransforms() = 0;                                                                // slot 84 (+0x2a0) // src: guess - server.dll:0x3fdccb
    virtual void VpSlot85() = 0;
    virtual void VpSlot86() = 0;
    virtual void VpSlot87() = 0;
    virtual void SimulatePhysicsStep(void* const* ppWorlds, int nWorldCount, float flDelta, int nSubsteps, void* pArgument) = 0; // slot 88 (+0x2c0) // src: guess - server.dll:0x3fc2eb
    virtual void VpSlot89() = 0;
    virtual void VpSlot90() = 0;
    virtual void EndPhysicsFrame() = 0;                                                                             // slot 91 (+0x2d8) // src: guess - server.dll:0x3fa23a
    virtual void VpSlot92() = 0;
    virtual void VpSlot93() = 0;
    virtual void FinishPhysicsStep(void* const* ppWorlds, int nWorldCount, float flDelta, int nSubsteps) = 0;       // slot 94 (+0x2f0) // src: guess - server.dll:0x3fc4ab
    virtual void VpSlot95() = 0;
    virtual void* CreateAggregateFromData(void* pData) = 0;                                                         // slot 96 (+0x300) // src: guess - server.dll:0xad324 VPhysXAggregateData_t (12 callers)
    virtual void DestroyAggregateData(void* pAggregate) = 0;                                                        // slot 97 (+0x308) // src: guess - server.dll:0xad342 (8 callers)
    virtual void SetPhysicsMultithreadingEnabled(bool bEnable) = 0;                                                 // slot 98 (+0x310) // src: guess - server.dll:0x3ff762
};

extern IVPhysics2* g_pPhysics2; // src: server.dll:0x1254548, client.dll:0x111be48
