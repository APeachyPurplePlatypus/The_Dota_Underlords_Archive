#pragma once
// src: RTTI (.?AVCParticleMgr@@, .?AVIParticleEffect@@, .?AVCNewParticleEffect@@,
//            .?AVIParticlesLibHost@@, .?AVCParticlesLibHost_Client@@ in client.dll);
//      imp:vstdlib.dll!DestroyThreadPool, imp:tier0.dll!g_pMemAlloc;
//      verified against client.dll:0xbc61b0, 0xbc7380, 0xbc74f0, 0xbc82a0, 0xbc8ba0, 0xbc8c70, 0xbc8dc0, 0xbc98f0.
// Source 2 client particleslib manager, effect, and host interface declarations.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "tier0_memalloc.h"
#include "tier1/utlobjectreference.h"
#include "tier1/utlorderedmap.h"

extern template class CUtlOrderedSet<UtlOrderedMapPair_t<const char*, void*>, uint16_t>;

struct Vector;
template <class T>
class CWeakHandle;
struct InfoForResourceTypeIParticleSystemDefinition;
class CParticleMgr;
class CNewParticleEffect;

// src: public/vstdlib/jobthread.h (IThreadPool::Stop at vtable slot 5, +0x28; imp:vstdlib.dll!DestroyThreadPool)
class IThreadPool {
public:
    virtual int AddRef() = 0;                       // slot 0 (+0x00)
    virtual int Release() = 0;                      // slot 1 (+0x08)
    virtual int NumThreads() = 0;                   // slot 2 (+0x10)
    virtual int NumIdleThreads() = 0;               // slot 3 (+0x18)
    virtual bool Start(const void* pStartParams) = 0; // slot 4 (+0x20)
    virtual void Stop(int nTimeout) = 0;            // slot 5 (+0x28)
};

extern "C" __declspec(dllimport) void DestroyThreadPool(IThreadPool* pPool);

// src: RTTI (.?AVIParticlesLibHost@@ / .?AVCParticlesLibHost_Client@@;
//      slots 0, 1, 7, 8, 10, 16 verified in work/src/client.dll/0x86a400_CParticlesLibHost_Client.cpp)
class IParticlesLibHost {
public:
    virtual float GetSimTime() = 0;                              // slot 0  (+0x00)
    virtual float GetRenderTime() = 0;                           // slot 1  (+0x08)
    virtual float GetFrameTime() = 0;                            // slot 2  (+0x10)
    virtual int GetMaxSplitScreenPlayers() = 0;                  // slot 3  (+0x18)
    virtual bool IsInSinglePlayer() = 0;                         // slot 4  (+0x20)
    virtual bool IsToolMode() = 0;                               // slot 5  (+0x28)
    virtual bool ShouldDrawParticles() = 0;                      // slot 6  (+0x30)
    virtual void UpdateAllEntityParticles(void* pArg) = 0;       // slot 7  (+0x38)
    virtual void FlushAndUpdateParticles() = 0;                  // slot 8  (+0x40)
    virtual void SimulateParticles(float flTimeDelta) = 0;       // slot 9  (+0x48)
    virtual void StopAllParticles() = 0;                         // slot 10 (+0x50)
    virtual void OnParticleEffectCreated(void* pEffect) = 0;     // slot 11 (+0x58)
    virtual void OnParticleEffectDestroyed(void* pEffect) = 0;   // slot 12 (+0x60)
    virtual void PreSimulateParticles() = 0;                     // slot 13 (+0x68)
    virtual void PostSimulateParticles() = 0;                    // slot 14 (+0x70)
    virtual void CreateParticleSceneObject() = 0;                // slot 15 (+0x78)
    virtual void DestroyParticleSceneObject() = 0;               // slot 16 (+0x80)
};

// src: public/particles/particles.h (CParticleCollection interface; GetFirstChild +0x50, GetNextSibling +0x58, IsFinished +0x110)
class IParticleCollection {
public:
    virtual ~IParticleCollection() = 0;                          // slot 0  (+0x00)
    virtual const char* GetName() const = 0;                     // slot 1  (+0x08)
    virtual void* GetDefinition() const = 0;                     // slot 2  (+0x10)
    virtual bool IsValid() const = 0;                            // slot 3  (+0x18)
    virtual int GetActiveParticleCount() const = 0;              // slot 4  (+0x20)
    virtual int GetMaxParticleCount() const = 0;                 // slot 5  (+0x28)
    virtual int GetHighestControlPoint() const = 0;              // slot 6  (+0x30)
    virtual IParticleCollection* GetParent() const = 0;          // slot 7  (+0x38)
    virtual void SetParent(IParticleCollection* pParent) = 0;    // slot 8  (+0x40)
    virtual void DetachFromParent() = 0;                         // slot 9  (+0x48)
    virtual IParticleCollection* GetFirstChild() = 0;            // slot 10 (+0x50)
    virtual IParticleCollection* GetNextSibling() = 0;           // slot 11 (+0x58)
    virtual void Restart() = 0;                                  // slot 12 (+0x60)
    virtual void Simulate(float flDt) = 0;                       // slot 13 (+0x68)
    virtual void SkipToTime(float flTime) = 0;                   // slot 14 (+0x70)
    virtual void SetControlPoint(int nPoint, const float* pVec) = 0;        // slot 15 (+0x78)
    virtual void SetControlPointOrientation(int nPoint, const float* pQ) = 0; // slot 16 (+0x80)
    virtual void SetControlPointEntity(int nPoint, void* pEnt) = 0;         // slot 17 (+0x88)
    virtual void SetControlPointForwardVector(int nPoint, const float* pV) = 0; // slot 18 (+0x90)
    virtual void SetControlPointUpVector(int nPoint, const float* pV) = 0;  // slot 19 (+0x98)
    virtual void SetControlPointRightVector(int nPoint, const float* pV) = 0; // slot 20 (+0xa0)
    virtual void SetDormant(bool bDormant) = 0;                  // slot 21 (+0xa8)
    virtual bool IsDormant() const = 0;                          // slot 22 (+0xb0)
    virtual void SetRenderable(bool bRenderable) = 0;            // slot 23 (+0xb8)
    virtual bool IsRenderable() const = 0;                       // slot 24 (+0xc0)
    virtual void SetFrozen(bool bFrozen) = 0;                    // slot 25 (+0xc8)
    virtual bool IsFrozen() const = 0;                           // slot 26 (+0xd0)
    virtual void SetDrawInWorldSpace(bool bWorldSpace) = 0;      // slot 27 (+0xd8)
    virtual void SetBoundsDirty() = 0;                           // slot 28 (+0xe0)
    virtual bool HasValidBounds() const = 0;                     // slot 29 (+0xe8)
    virtual void UpdateBounds() = 0;                             // slot 30 (+0xf0)
    virtual void StopEmission(bool bInfiniteOnly) = 0;           // slot 31 (+0xf8)
    virtual void StartEmission(bool bInfiniteOnly) = 0;          // slot 32 (+0x100)
    virtual bool IsEmissionStopped() const = 0;                  // slot 33 (+0x108)
    virtual bool IsFinished() = 0;                               // slot 34 (+0x110)
};

// src: public/particles/particles.h (IParticleSystemMgr::SetSimulationTime at slot 26, +0xd0; client.dll:0x111be08)
class IParticleSystemMgr {
public:
    virtual bool Connect(void* pFactory) = 0;                    // slot 0  (+0x00)
    virtual void Disconnect() = 0;                               // slot 1  (+0x08)
    virtual void* QueryInterface(const char* pName) = 0;         // slot 2  (+0x10)
    virtual int Init() = 0;                                      // slot 3  (+0x18)
    virtual void Shutdown() = 0;                                 // slot 4  (+0x20)
    virtual void PreShutdown() = 0;                              // slot 5  (+0x28)
    virtual const void* GetDependencies() = 0;                   // slot 6  (+0x30)
    virtual int GetTier() = 0;                                   // slot 7  (+0x38)
    virtual void Reconnect(void* pFactory, const char* pName) = 0; // slot 8 (+0x40)
    virtual bool IsSingleton() = 0;                              // slot 9  (+0x48)
    virtual int GetBuildType() = 0;                              // slot 10 (+0x50)
    virtual bool ShouldValidate() = 0;                           // slot 11 (+0x58)
    virtual void OnInitComplete() = 0;                           // slot 12 (+0x60)
    virtual IParticleCollection* CreateParticleCollection(const char* pName) = 0; // slot 13 (+0x68)
    virtual void DestroyParticleCollection(IParticleCollection* pColl) = 0;       // slot 14 (+0x70)
    virtual CWeakHandle<InfoForResourceTypeIParticleSystemDefinition> FindParticleSystem(const char* pName, bool bCreate = true) = 0; // slot 15 (+0x78) // src: client.dll:0xbc38d0
    virtual void PrecacheParticleSystem(const char* pName) = 0;  // slot 16 (+0x80)
    virtual int GetParticleSystemCount() const = 0;              // slot 17 (+0x88)
    virtual const char* GetParticleSystemName(int nIndex) const = 0; // slot 18 (+0x90)
    virtual int GetParticleSystemIndex(const char* pName) const = 0; // slot 19 (+0x98)
    virtual void SetLastSimulationTime(float flTime) = 0;        // slot 20 (+0xa0)
    virtual float GetLastSimulationTime() const = 0;             // slot 21 (+0xa8)
    virtual void SetLastSimulationDuration(float flDuration) = 0; // slot 22 (+0xb0)
    virtual float GetLastSimulationDuration() const = 0;         // slot 23 (+0xb8)
    virtual void SetFallbackParameters(int nType, float flVal) = 0; // slot 24 (+0xc0)
    virtual void UpdateFallbackParameters() = 0;                 // slot 25 (+0xc8)
    virtual void SetSimulationTime(float flTime) = 0;            // slot 26 (+0xd0)
    virtual float GetCurrentSimulationTime() = 0;                // slot 27 (+0xd8) // src: client.dll:0xbc48e0
};

extern IParticleSystemMgr* g_pParticleSystemMgr; // src: client.dll:0x111be08

// src: RTTI (.?AVIParticleEffect@@, .?AVCNewParticleEffect@@ in client.dll)
class IParticleEffect {
public:
    virtual void Update(float flTimeDelta) = 0;                  // slot 0 (+0x00)
    virtual ~IParticleEffect() = 0;                              // slot 1 (+0x08)
    virtual void SetShouldDelete(bool bShouldDelete) = 0;        // slot 2 (+0x10)
    virtual bool ShouldDelete() const = 0;                       // slot 3 (+0x18)
    virtual void Simulate(float flTimeDelta) = 0;                // slot 4 (+0x20)
    virtual void Render() = 0;                                   // slot 5 (+0x28)
    virtual void OnRemovedFromMgr() = 0;                         // slot 6 (+0x30)

    CUtlReferenceList<CNewParticleEffect> m_References;          // +0x08 (src: client.dll:0x743549, head of the references to the effect)
    IParticleEffect* m_pNext;                                    // +0x10
    IParticleEffect* m_pPrev;                                    // +0x18
};
static_assert(offsetof(IParticleEffect, m_pNext) == 0x10, "IParticleEffect::m_pNext");
static_assert(offsetof(IParticleEffect, m_pPrev) == 0x18, "IParticleEffect::m_pPrev");

class CNewParticleEffect : public IParticleEffect {
public:
    void StopEmission(bool bInfiniteOnly, bool bRemoveAllParticles, bool bWakeOnStop, bool bPlayEndCap); // src: client.dll:0xbc6750 (used by 0xbc48e0, 0xbc4a90)
    void MarkDestroyImmediately();                                                                       // src: client.dll:0xbc6700 (used by 0xbc4a90)
    void DecrementRefCount(); // src: client.dll:0xbc61b0 (51 B, exact-refs)
    void SetControlPoint(int nControlPoint, const Vector& vecValue); // src: client.dll:0xbc64f0 (public SDK CNewParticleEffect::SetControlPoint)

    IParticleCollection* m_pCollection;                          // +0x20
    void* m_pParticleSystemDef;                                  // +0x28
    uint8_t m_nFlags;                                            // +0x30
    uint8_t m_nReservedFlags31;                                  // +0x31
    uint16_t m_nSortKey;                                         // +0x32
    float m_flStartTime;                                         // +0x34
    float m_flLastSimTime;                                       // +0x38
    float m_flSortRadius;                                        // +0x3c
    float m_vSortOrigin[3];                                      // +0x40 (src: client.dll:0xbc6137)
    int32_t m_nBoundingState;                                    // +0x4c
    void* m_pOwnerEntity;                                        // +0x50
    void* m_pSceneObject;                                        // +0x58
    CParticleMgr* m_pParticleMgr;                                // +0x60 (src: client.dll:0xbc6657)
    void* m_pControlPointData;                                   // +0x68
    float m_vBoundsMin[3];                                       // +0x70
    float m_vBoundsMax[3];                                       // +0x7c
    int32_t m_nSplitScreenSlot;                                  // +0x88 (src: client.dll:0xbc664f)
    int32_t m_nControlPointMask;                                 // +0x8c
    void* m_pFallbackEffect;                                     // +0x90
    const char* m_pszDebugName;                                  // +0x98
    uint64_t m_nCreationTick;                                    // +0xa0
    void* m_pSoundContext;                                       // +0xa8
    int32_t m_nRefCount;                                         // +0xb0 (src: client.dll:0xbc61b6)
};
static_assert(offsetof(CNewParticleEffect, m_pCollection) == 0x20, "CNewParticleEffect::m_pCollection");
static_assert(offsetof(CNewParticleEffect, m_nFlags) == 0x30, "CNewParticleEffect::m_nFlags");
static_assert(offsetof(CNewParticleEffect, m_vSortOrigin) == 0x40, "CNewParticleEffect::m_vSortOrigin");
static_assert(offsetof(CNewParticleEffect, m_pParticleMgr) == 0x60, "CNewParticleEffect::m_pParticleMgr");
static_assert(offsetof(CNewParticleEffect, m_nSplitScreenSlot) == 0x88, "CNewParticleEffect::m_nSplitScreenSlot");
static_assert(offsetof(CNewParticleEffect, m_nRefCount) == 0xb0, "CNewParticleEffect::m_nRefCount");

// src: client.dll:0xbc5f90 (called by CParticleMgr::RemoveEffect at 0xbc8dc0)
void DetachParticleEffectSceneObjects(CNewParticleEffect* pEffect);

struct CParticleEffectVector {
    int32_t m_Size;
    CUtlDirectMemory<void*, int32_t> m_Memory;

    ~CParticleEffectVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CParticleEffectVector) == 0x18, "CParticleEffectVector size");

// src: RTTI (.?AVCParticleMgr@@ in client.dll, vtable 0xcdee78, sizeof == 0xb0)
class CParticleMgr {
public:
    virtual ~CParticleMgr();                                     // src: client.dll:0xbc7380 (279 B) / 0xbc74f0 (322 B)
    bool Init(IParticlesLibHost* pHost);                         // src: client.dll:0xbc8ba0 (195 B)
    void Shutdown();                                             // src: client.dll:0xbc98f0 (183 B)
    void UpdateSimulationTime();                                 // src: client.dll:0xbc8c70 (50 B)
    void RemoveEffect(CNewParticleEffect* pEffect);              // src: client.dll:0xbc8dc0 (113 B)

private:
    inline void ReleaseResources() {
        while (m_pEffectList) {
            IParticleEffect* pNext = m_pEffectList->m_pNext;
            delete m_pEffectList;
            m_pEffectList = pNext;
        }
        if (m_pHost) {
            m_pHost->DestroyParticleSceneObject();
            m_pHost = nullptr;
        }
        if (m_pSimThreadPool) {
            m_pSimThreadPool->Stop(-1);
            DestroyThreadPool(m_pSimThreadPool);
            m_pSimThreadPool = nullptr;
        }
        if (m_pAsyncThreadPool) {
            m_pAsyncThreadPool->Stop(-1);
            DestroyThreadPool(m_pAsyncThreadPool);
            m_pAsyncThreadPool = nullptr;
        }
        m_bInitialized = false;
    }

public:
    IParticlesLibHost* m_pHost;                                  // +0x08
    bool m_bInitialized;                                         // +0x10
    IParticleEffect* m_pEffectList;                              // +0x18
    CParticleEffectVector m_Effects;                             // +0x20..+0x38
    float m_flLastSimTime;                                       // +0x38
    float m_flFrameTime;                                         // +0x3c
    int32_t m_nActiveEffectCount;                                // +0x40
    int32_t m_nSimFrameIndex;                                    // +0x44
    void* m_pDefaultSceneObject;                                 // +0x48
    void* m_pLightingContext;                                    // +0x50
    void* m_pSimContext;                                         // +0x58
    void* m_pBatchQueue;                                         // +0x60
    void* m_pPendingRemoveHead;                                  // +0x68
    void* m_pPendingRemoveTail;                                  // +0x70
    CUtlOrderedSet<UtlOrderedMapPair_t<const char*, void*>, uint16_t> m_NamedEffects; // +0x78..+0xa0
    IThreadPool* m_pSimThreadPool;                               // +0xa0
    IThreadPool* m_pAsyncThreadPool;                             // +0xa8
};
static_assert(offsetof(CParticleMgr, m_pHost) == 0x08, "CParticleMgr::m_pHost");
static_assert(offsetof(CParticleMgr, m_bInitialized) == 0x10, "CParticleMgr::m_bInitialized");
static_assert(offsetof(CParticleMgr, m_pEffectList) == 0x18, "CParticleMgr::m_pEffectList");
static_assert(offsetof(CParticleMgr, m_Effects) == 0x20, "CParticleMgr::m_Effects");
static_assert(offsetof(CParticleMgr, m_NamedEffects) == 0x78, "CParticleMgr::m_NamedEffects");
static_assert(offsetof(CParticleMgr, m_pSimThreadPool) == 0xa0, "CParticleMgr::m_pSimThreadPool");
static_assert(offsetof(CParticleMgr, m_pAsyncThreadPool) == 0xa8, "CParticleMgr::m_pAsyncThreadPool");
static_assert(sizeof(CParticleMgr) == 0xb0, "CParticleMgr size");

int CountParticleCollections(IParticleCollection* pCollection);  // src: client.dll:0xbc82a0 (72 B)
