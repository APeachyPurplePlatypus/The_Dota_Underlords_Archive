#pragma once
// src: build 552 libparticles.dylib CParticleSystemMgr (48 slots, RTTI verified) ("ParticleSystemMgr003")
//      + public/particles/particles.h + Windows call-site verification on client.dll:0x111be08:
//        slot 15 (+0x78): FindParticleSystem
//        slot 17 (+0x88): CreateParticleCollectionByName
//        slot 18 (+0x90): CreateParticleCollectionByHandle
//        slot 26 (+0xd0): SetSimulationTime (client.dll:0xbc8c70)
//        slot 27 (+0xd8): BeginFrameSimulation (client.dll:0xbc197e)
//        slot 28 (+0xe0): EndFrameSimulation (client.dll:0xbca2d7, Particles/Budget_SimulationUS)
//        slot 31 (+0xf8): CreateParticleSceneObject (client.dll:0xbc5cef)
//        slot 36 (+0x120): UpdateParticleSystemBounds (client.dll:0x86cfaf)
//        slot 40 (+0x140): SetParticleRenderFlags (client.dll:0x753979)
//        slot 42 (+0x150): FlushParticleSnapshots (client.dll:0x2c3b30)
//        slot 43 (+0x158): CreateParticleSnapshot (client.dll:0x742a9f, _procedural_particle_snapshot.vsnap)
//        slot 44 (+0x160): ReleaseParticleSnapshot (client.dll:0x7431e1)

#include <stdint.h>
#include "iapp_system.h"

#ifndef SOURCE2_IPARTICLESYSTEMMGR_DEFINED
#define SOURCE2_IPARTICLESYSTEMMGR_DEFINED

class IParticleSystemMgr : public IAppSystem {
public:
    virtual void PmSlot11() = 0;
    virtual void PmSlot12() = 0;
    virtual void PmSlot13() = 0;
    virtual void PmSlot14() = 0;
    virtual void* FindParticleSystem(const char* pszName, void* pArg2 = nullptr, void* pArg3 = nullptr) = 0; // slot 15 (+0x78)
    virtual void PmSlot16() = 0;
    virtual void* CreateParticleCollectionByName(const char* pszName, void* pArg2, void* pArg3, void* pArg4, float flDelay, void* pArg5) = 0; // slot 17 (+0x88)
    virtual void* CreateParticleCollectionByHandle(void* hHandle, void* pArg2, void* pArg3, void* pArg4, float flDelay, void* pArg5) = 0;     // slot 18 (+0x90)
    virtual void PmSlot19() = 0;
    virtual void PmSlot20() = 0;
    virtual void PmSlot21() = 0;
    virtual void PmSlot22() = 0;
    virtual void PmSlot23() = 0;
    virtual void PmSlot24() = 0;
    virtual void PmSlot25() = 0;
    virtual void SetSimulationTime(float flTime) = 0;                                                              // slot 26 (+0xd0)
    virtual void BeginFrameSimulation() = 0;                                                                       // slot 27 (+0xd8) // src: guess - client.dll:0xbc197e 0-arg
    virtual void EndFrameSimulation(float flDuration, float flUnused = 0.0f) = 0;                                  // slot 28 (+0xe0) // src: guess - client.dll:0xbca2d7 Particles/Budget_SimulationUS
    virtual void PmSlot29() = 0;
    virtual void PmSlot30() = 0;
    virtual void* CreateParticleSceneObject(void* pCollection, void* pWorld, bool bFlag, void* pArg4 = nullptr, float flArg = 0.0f) = 0; // slot 31 (+0xf8) // src: guess - client.dll:0xbc5cef
    virtual void PmSlot32() = 0;
    virtual void PmSlot33() = 0;
    virtual void PmSlot34() = 0;
    virtual void PmSlot35() = 0;
    virtual void UpdateParticleSystemBounds(void* pTarget, float flArg1, float flArg2) = 0;                        // slot 36 (+0x120) // src: guess - client.dll:0x86cfaf
    virtual const char* GetParticleAttributeName(int nAttribute) const = 0;                                        // slot 37 (+0x128) // src: guess - returns "unknown"
    virtual void PmSlot38() = 0;
    virtual void PmSlot39() = 0;
    virtual void SetParticleRenderFlags(uint32_t nFlags) = 0;                                                      // slot 40 (+0x140) // src: guess - client.dll:0x753979
    virtual void PmSlot41() = 0;
    virtual void FlushParticleSnapshots() = 0;                                                                     // slot 42 (+0x150) // src: guess - client.dll:0x2c3b30
    virtual void** CreateParticleSnapshot(void** pOutHandle) = 0;                                                  // slot 43 (+0x158) // src: guess - client.dll:0x742a9f _procedural_particle_snapshot.vsnap
    virtual void ReleaseParticleSnapshot(void* pHandle, int nFlags, void* pArg3 = nullptr) = 0;                    // slot 44 (+0x160) // src: guess - client.dll:0x7431e1
};

extern IParticleSystemMgr* g_pParticleSystemMgr; // src: client.dll:0x111be08

#endif // SOURCE2_IPARTICLESYSTEMMGR_DEFINED
