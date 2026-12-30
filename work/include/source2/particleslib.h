#pragma once
// src: RTTI (.?AVCParticleMgr@@, .?AVIParticleEffect@@, .?AVCNewParticleEffect@@,
//            .?AVIParticlesLibHost@@, .?AVCParticlesLibHost_Client@@ in client.dll);
//      imp:vstdlib.dll!DestroyThreadPool, imp:tier0.dll!g_pMemAlloc;
//      verified against client.dll:0xbc61b0, 0xbc7380, 0xbc74f0, 0xbc82a0, 0xbc8ba0, 0xbc8c70, 0xbc8dc0, 0xbc98f0.
// Source 2 client particleslib manager, effect, and host interface declarations.

#include <functional>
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
struct InfoForResourceTypeIParticleSnapshot;
class CParticleMgr;
class CNewParticleEffect;
class CParticleProperty;
class CSceneObject;
class Vector;

// src: client.dll:0xbc5ea9 (component-wise Vector assignment from global vec3_origin)
struct ParticleBoundsVec3 {
    float x;
    float y;
    float z;

    ParticleBoundsVec3& operator=(const ParticleBoundsVec3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
static_assert(sizeof(ParticleBoundsVec3) == 12, "ParticleBoundsVec3 size");

// src: client.dll:0xbc6020 (CUtlBlockMemory<std::function<void()>> backing CNewParticleEffect callback vector)
struct CParticleCallbackBlockMemory {
    std::function<void()>** m_pBlocks;
    int32_t m_nNumBlocks;
    uint32_t m_nMask : 27;
    uint32_t m_nShift : 5;

    ~CParticleCallbackBlockMemory() {
        Purge();
    }

    std::function<void()>& operator[](int i) {
        return m_pBlocks[i >> m_nShift][i & static_cast<int>(m_nMask)];
    }

    void Purge() {
        if (m_pBlocks) {
            for (int i = 0; i < m_nNumBlocks; ++i) {
                g_pMemAlloc->Free(m_pBlocks[i]);
            }
            m_nNumBlocks = 0;
            g_pMemAlloc->Free(m_pBlocks);
            m_pBlocks = nullptr;
        }
    }
};
static_assert(sizeof(CParticleCallbackBlockMemory) == 0x10, "CParticleCallbackBlockMemory size");

// src: client.dll:0xbc6020 (231 B, 3ch: 0xbc6020, 0xbc6042, 0xbc609a)
struct CParticleCallbackBlockVector {
    int32_t m_Size;
    CParticleCallbackBlockMemory m_Memory;

    ~CParticleCallbackBlockVector() {
        Purge();
    }

    void RemoveAll() {
        for (int i = m_Size; --i >= 0;) {
            m_Memory[i].~function();
        }
        m_Size = 0;
    }

    void Purge(); // src: client.dll:0xbc6020 (231 B, 3ch)
};
static_assert(sizeof(CParticleCallbackBlockVector) == 0x18, "CParticleCallbackBlockVector size");

// src: client.dll:0xbc55dc (virtual destructor slot 0 deleted by ~CNewParticleEffect)
class IParticleControlPointData {
public:
    virtual ~IParticleControlPointData() = 0;
};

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
    virtual void SkipToTimeSingle(float flTime) = 0;             // slot 14 (+0x70)
    virtual void SetControlPoint(int nPoint, const float* pVec) = 0;        // slot 15 (+0x78)
    virtual void SetControlPointOrientation(int nPoint, const float* pQ) = 0; // slot 16 (+0x80)
    virtual void SetControlPointEntity(int nPoint, void* pEnt) = 0;         // slot 17 (+0x88)
    virtual void SetControlPointForwardVector(int nPoint, const float* pV) = 0; // slot 18 (+0x90)
    virtual void SetControlPointSnapshot(int nPoint, CWeakHandle<InfoForResourceTypeIParticleSnapshot> hSnapshot) = 0; // slot 19 (+0x98), src: client.dll:0x73f614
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
    virtual void SkipToTime(float flTime, bool bUnk) = 0;        // slot 32 (+0x100), src: client.dll:0x73f6af
    virtual bool IsEmissionStopped() const = 0;                  // slot 33 (+0x108)
    virtual bool IsFinished() = 0;                               // slot 34 (+0x110)
    virtual float GetNextSleepTime() = 0;                        // slot 35 (+0x118) // src: client.dll:0xbc49ee (guess: name)
    virtual void SetControlPointModel(int nPoint, void* pModel) = 0;               // slot 36 (+0x120)
    virtual void SetControlPointHitbox(int nPoint, int nHitbox) = 0;               // slot 37 (+0x128)
    virtual void SetControlPointObject(int nPoint, void* pObject) = 0;             // slot 38 (+0x130)
    virtual void SetControlPointPosition(int nPoint, const ParticleBoundsVec3& v) = 0; // slot 39 (+0x138)
    virtual void SetControlPointForward(int nPoint, const ParticleBoundsVec3& v) = 0;  // slot 40 (+0x140)
    virtual void SetControlPointUp(int nPoint, const ParticleBoundsVec3& v) = 0;       // slot 41 (+0x148)
    virtual void SetControlPointRight(int nPoint, const ParticleBoundsVec3& v) = 0;    // slot 42 (+0x150)
    virtual void SetControlPointData(int nPoint, const void* pData) = 0;           // slot 43 (+0x158)
    virtual void GetControlPointPosition(int nPoint, ParticleBoundsVec3* pOut) const = 0; // slot 44 (+0x160)
    virtual void SetNeedsBBoxUpdate(bool bNeedsUpdate) = 0;                        // slot 45 (+0x168)
    virtual bool IsBoundsValid() const = 0;                                        // slot 46 (+0x170)
    virtual const ParticleBoundsVec3& GetBoundsMin() const = 0;                    // slot 47 (+0x178)
    virtual const ParticleBoundsVec3& GetBoundsMax() const = 0;                    // slot 48 (+0x180)
    virtual void SetBoundsRadius(float flRadius) = 0;                              // slot 49 (+0x188)
    virtual void SetBoundsFallback(const Vector& vFallback) = 0;                   // slot 50 (+0x190)
    virtual void SetBoundsMinValue(Vector vMin) = 0;                               // slot 51 (+0x198)
    virtual void SetBoundsMaxValue(Vector vMax) = 0;                               // slot 52 (+0x1a0)
    virtual void RecomputeBounds() = 0;                                            // slot 53 (+0x1a8)
    virtual void SetControlPointScale(int nPoint, float flScale) = 0;              // slot 54 (+0x1b0)
    virtual void SetControlPointTint(int nPoint, const float* pTint) = 0;          // slot 55 (+0x1b8)
    virtual void SetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a) = 0;         // slot 56 (+0x1c0)
    virtual void SetControlPointAttachment(int nPoint, int nAttach) = 0;           // slot 57 (+0x1c8)
    virtual void SetControlPointBone(int nPoint, int nBone) = 0;                   // slot 58 (+0x1d0)
    virtual void SetControlPointOffset(int nPoint, const Vector& vOff) = 0;        // slot 59 (+0x1d8)
    virtual void SetControlPointSnapshotPtr(int nPoint, void* pSnapshot) = 0;      // slot 60 (+0x1e0)
    virtual void SetControlPointNamedValue(int nPoint, const char* pszVal) = 0;    // slot 61 (+0x1e8)
    virtual void SetControlPointTexture(int nPoint, void* pTexture) = 0;           // slot 62 (+0x1f0)
    virtual void SetControlPointMaterial(int nPoint, void* pMat) = 0;              // slot 63 (+0x1f8)
    virtual void SetControlPointString(int nPoint, const char* pszStr) = 0;        // slot 64 (+0x200)
    virtual void SetControlPointAudio(int nPoint, void* pAudio) = 0;               // slot 65 (+0x208)
    virtual void SetControlPointPath(int nPoint, void* pPath) = 0;                 // slot 66 (+0x210)
    virtual void SetControlPointLight(int nPoint, void* pLight) = 0;               // slot 67 (+0x218)
    virtual void SetControlPointCamera(int nPoint, void* pCam) = 0;                // slot 68 (+0x220)
    virtual void SetControlPointMesh(int nPoint, void* pMesh) = 0;                 // slot 69 (+0x228)
    virtual void SetControlPointSkeleton(int nPoint, void* pSkel) = 0;             // slot 70 (+0x230)
    virtual void SetControlPointPhysics(int nPoint, void* pPhys) = 0;              // slot 71 (+0x238)
    virtual void SetControlPointCloth(int nPoint, void* pCloth) = 0;               // slot 72 (+0x240)
    virtual void SetFreeze(bool bFrozen) = 0;                                      // slot 73 (+0x248) // src: client.dll:0x742920
    virtual void SetControlPointFlex(int nPoint, void* pFlex) = 0;                 // slot 74 (+0x250)
    virtual void SetControlPointSequence(int nPoint, int nSeq) = 0;                // slot 75 (+0x258)
    virtual void SetControlPointCycle(int nPoint, float flCycle) = 0;              // slot 76 (+0x260)
    virtual void SetControlPointPlaybackRate(int nPoint, float flRate) = 0;        // slot 77 (+0x268)
    virtual void SetControlPointPoseParam(int nPoint, float flVal) = 0;            // slot 78 (+0x270)
    virtual void SetControlPointSkin(int nPoint, int nSkin) = 0;                   // slot 79 (+0x278)
    virtual void SetControlPointBodyGroup(int nPoint, int nGroup) = 0;             // slot 80 (+0x280)
    virtual void SetControlPointTeam(int nPoint, int nTeam) = 0;                   // slot 81 (+0x288)
    virtual void SetControlPointOwner(int nPoint, void* pOwner) = 0;               // slot 82 (+0x290)
    virtual void SetControlPointWorld(int nPoint, void* pWorld) = 0;               // slot 83 (+0x298)
    virtual void SetSceneObject(CSceneObject* pSceneObj) = 0;                      // slot 84 (+0x2a0)
    virtual CSceneObject* GetSceneObject() = 0;                                    // slot 85 (+0x2a8) // src: client.dll:0xbc560f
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
    virtual void DeleteParticleCollection(IParticleCollection* pColl) = 0; // slot 19 (+0x98) // src: client.dll:0xbc563e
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

// src: RTTI (.?AVIParticleEffect@@, .?AVCNewParticleEffect@@ in client.dll; sizeof(IParticleEffect) == 8 at client.dll:0xbc5748)
class IParticleEffect {
public:
    virtual void Update(float flTimeDelta) = 0;                  // slot 0 (+0x00)
    virtual ~IParticleEffect() {}                                // slot 1 (+0x08)
    virtual void SetShouldDelete(bool bShouldDelete) = 0;        // slot 2 (+0x10)
    virtual bool ShouldDelete() const = 0;                       // slot 3 (+0x18)
    virtual void Simulate(float flTimeDelta) = 0;                // slot 4 (+0x20)
    virtual void Render() = 0;                                   // slot 5 (+0x28)
    virtual void OnRemovedFromMgr() = 0;                         // slot 6 (+0x30)
};
static_assert(sizeof(IParticleEffect) == 8, "IParticleEffect size");

class CNewParticleEffect : public IParticleEffect {
public:
    ~CNewParticleEffect() override; // src: client.dll:0xbc55b0 (378 B, 8ch)
    void StopEmission(bool bInfiniteOnly, bool bRemoveAllParticles, bool bWakeOnStop, bool bPlayEndCap); // src: client.dll:0xbc6750 (used by 0xbc48e0, 0xbc4a90)
    void MarkDestroyImmediately();                                                                       // src: client.dll:0xbc6700 (used by 0xbc4a90)
    void DecrementRefCount(); // src: client.dll:0xbc61b0 (51 B, exact-refs)
    void SetControlPoint(int nControlPoint, const Vector& vecValue); // src: client.dll:0xbc64f0 (public SDK CNewParticleEffect::SetControlPoint)

    CUtlReferenceList<CNewParticleEffect> m_References;          // +0x08 (src: client.dll:0x743549, 0xbc56c9)
    CNewParticleEffect* m_pNext;                                 // +0x10
    CNewParticleEffect* m_pPrev;                                 // +0x18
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
    CParticleProperty* m_pSceneObject;                           // +0x58 (CParticleProperty* owner; src: client.dll:0xbc55f2, 0xbc3d49)
    CParticleMgr* m_pParticleMgr;                                // +0x60 (src: client.dll:0xbc6657)
    IParticleControlPointData* m_pControlPointData;              // +0x68 (src: client.dll:0xbc55dc)
    float m_vBoundsMin[3];                                       // +0x70
    float m_vBoundsMax[3];                                       // +0x7c
    int32_t m_nSplitScreenSlot;                                  // +0x88 (src: client.dll:0xbc664f)
    int32_t m_nControlPointMask;                                 // +0x8c
    void* m_pFallbackEffect;                                     // +0x90
    CParticleCallbackBlockVector m_Callbacks;                    // +0x98..+0xb0 (src: client.dll:0xbc5648, 0xbc6020)
    int32_t m_nRefCount;                                         // +0xb0 (src: client.dll:0xbc61b6)
};
static_assert(offsetof(CNewParticleEffect, m_pNext) == 0x10, "CNewParticleEffect::m_pNext");
static_assert(offsetof(CNewParticleEffect, m_pPrev) == 0x18, "CNewParticleEffect::m_pPrev");
static_assert(offsetof(CNewParticleEffect, m_pCollection) == 0x20, "CNewParticleEffect::m_pCollection");
static_assert(offsetof(CNewParticleEffect, m_nFlags) == 0x30, "CNewParticleEffect::m_nFlags");
static_assert(offsetof(CNewParticleEffect, m_vSortOrigin) == 0x40, "CNewParticleEffect::m_vSortOrigin");
static_assert(offsetof(CNewParticleEffect, m_pParticleMgr) == 0x60, "CNewParticleEffect::m_pParticleMgr");
static_assert(offsetof(CNewParticleEffect, m_nSplitScreenSlot) == 0x88, "CNewParticleEffect::m_nSplitScreenSlot");
static_assert(offsetof(CNewParticleEffect, m_Callbacks) == 0x98, "CNewParticleEffect::m_Callbacks");
static_assert(offsetof(CNewParticleEffect, m_nRefCount) == 0xb0, "CNewParticleEffect::m_nRefCount");
static_assert(sizeof(CNewParticleEffect) == 0xb8, "CNewParticleEffect size");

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
            CNewParticleEffect* pNext = m_pEffectList->m_pNext;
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
    CNewParticleEffect* m_pEffectList;                           // +0x18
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
