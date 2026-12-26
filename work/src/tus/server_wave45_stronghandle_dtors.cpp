// src: RTTI (.?AVCBaseCubemap@@ 0xe1a1b0, .?AVIToolObject@@ 0xe1ac08,
//      .?AVCPointSpotlight@@, .?AVCEnvSky@@ 0xe179b8, .?AVCParticleSystem@@,
//      .?AVCEnvBeam@@, .?AVCPostProcessingVolume@@ 0xe1d918/0xe1e038,
//      .?AVCGameEventListener@@ 0xc8cc20, .?AVIGameEventListener2@@ 0xc8cc08)
// Targets (9 server.dll functions = 2,258 B):
//   server.dll:0xba4400 (230 B) — CModelStateSubStr::MoveTo
//   server.dll:0xba4340 (185 B) — CModelStateSubStr::Reset
//   server.dll:0xba3a00 (181 B) — CModelStateSubStr::~CModelStateSubStr
//   server.dll:0x3b3810 (175 B) — CBaseCubemap::??_G
//   server.dll:0x902470 (406 B) — CPointSpotlight::??_G
//   server.dll:0x3b85c0 (306 B) — CEnvSky::??_G
//   server.dll:0x762e30 (296 B) — CParticleSystem::??_G
//   server.dll:0x82db90 (227 B) — CEnvBeam::??_G
//   server.dll:0x3d3ac0 (252 B) — CPostProcessingVolume::??_G
// Recipe: game area, MSVC 14.29.30148 /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/resource_strong_handle.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

class IMemAllocRegion {
public:
    virtual void Slot00() = 0;
    virtual void* Alloc(size_t nSize) = 0;                 // +0x08
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Slot20() = 0;
    virtual void Free(void* pMem) = 0;                     // +0x28
    virtual void Slot30() = 0;
    virtual void Slot38() = 0;
    virtual void Slot40() = 0;
    virtual void Slot48() = 0;
    virtual void FreeRegion(uint8_t nTag, void* pMem) = 0; // +0x50
};

typedef CStrongHandle<InfoForResourceTypeIMaterial2> CServerStrongHandle;

// ============================================================================
// 1-3. CModelStateSubStr (0xba4400 230 B, 0xba4340 185 B, 0xba3a00 181 B)
// ============================================================================
struct CModelStateSubAux {
    static void ReleaseAux(void* pAux); // src: server.dll:0x993490
};

struct StrongHandleMovable {
    ResourceHandle_t m_pBinding;

    void Release() {
        if (m_pBinding && g_pResourceHandleUtils) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                    m_pBinding, RLTG_STRONGHANDLE, (uintptr_t)this);
            }
            --m_pBinding->m_nRefCount;
            if (g_pResourceHandleUtils && m_pBinding->m_nRefCount == 0) {
                g_pResourceHandleUtils->DeleteResource(m_pBinding);
            }
        }
        m_pBinding = nullptr;
    }

    StrongHandleMovable& operator=(const StrongHandleMovable& other) {
        if (m_pBinding && g_pResourceHandleUtils) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                    m_pBinding, RLTG_STRONGHANDLE, (uintptr_t)this);
            }
            --m_pBinding->m_nRefCount;
            if (g_pResourceHandleUtils && m_pBinding->m_nRefCount == 0) {
                g_pResourceHandleUtils->DeleteResource(m_pBinding);
            }
            m_pBinding = nullptr;
        }
        m_pBinding = other.m_pBinding;
        if (m_pBinding) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(
                    m_pBinding, RLTG_STRONGHANDLE, (uintptr_t)this);
            }
            _InterlockedIncrement(&m_pBinding->m_nRefCount.m_value);
        }
        return *this;
    }

    ~StrongHandleMovable() {
        if (m_pBinding && g_pResourceHandleUtils) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                    m_pBinding, RLTG_STRONGHANDLE, (uintptr_t)this);
            }
            --m_pBinding->m_nRefCount;
            if (g_pResourceHandleUtils && m_pBinding->m_nRefCount == 0) {
                g_pResourceHandleUtils->DeleteResource(m_pBinding);
            }
            m_pBinding = nullptr;
        }
    }
};

struct ModelParamVec3 {
    float x;
    float y;
    float z;
};

struct CModelStateSubStr {
    StrongHandleMovable m_hResource; // +0x00
    void* m_pRegionPtr;              // +0x08
    void* m_pAuxObj;                 // +0x10
    uint8_t m_bOwned;                // +0x18
    uint8_t m_bLoaded;               // +0x19
    uint16_t m_nFlags1a;             // +0x1a
    ModelParamVec3 m_vecParam1c;     // +0x1c..+0x27
    uint64_t m_ullTail28;            // +0x28

    void FreeOwned() {
        if (m_bOwned) {
            if (m_pRegionPtr) {
                uintptr_t nAligned = reinterpret_cast<uintptr_t>(m_pRegionPtr) & ~static_cast<uintptr_t>(7);
                void* pHeader = *reinterpret_cast<void**>(nAligned - 8);
                reinterpret_cast<IMemAllocRegion*>(g_pMemAlloc)->FreeRegion(0x37, pHeader);
            }
            if (m_pAuxObj) {
                CModelStateSubAux::ReleaseAux(m_pAuxObj);
            }
        }
        m_pRegionPtr = nullptr;
        m_pAuxObj = nullptr;
        m_bOwned = 0;
    }

    void MoveTo(CModelStateSubStr* pDst);
    void Reset();
    ~CModelStateSubStr();
};

void CModelStateSubStr::MoveTo(CModelStateSubStr* pDst)
{
    pDst->m_hResource = m_hResource;
    pDst->m_pRegionPtr = m_pRegionPtr;
    pDst->m_pAuxObj = m_pAuxObj;
    pDst->m_bOwned = m_bOwned;
    pDst->m_bLoaded = m_bOwned;
    pDst->m_vecParam1c = m_vecParam1c;
    m_pRegionPtr = nullptr;
    m_pAuxObj = nullptr;
    m_bOwned = 0;
}

void CModelStateSubStr::Reset()
{
    FreeOwned();
    m_hResource.Release();
    m_bLoaded = 0;
}

CModelStateSubStr::~CModelStateSubStr()
{
    FreeOwned();
    m_hResource.Release();
    m_bLoaded = 0;
}

// ============================================================================
// 4. server.dll:0x3b3810 (175 B) — CBaseCubemap::??_G (sizeof 0xe0)
// ============================================================================
class IToolObject {
public:
    virtual void ToolObjSlot0() {}
    virtual ~IToolObject() {}
};

class CBaseCubemap : public IToolObject {
public:
    virtual ~CBaseCubemap();

    uint64_t m_ullCubemapHeader;                      // +0x08
    CServerStrongHandle m_hCubemapTex;                // +0x10
    uint64_t m_aCubemapFields[(0xe0 - 0x18) / 8];     // +0x18..+0xdf
};
static_assert(sizeof(CBaseCubemap) == 0xe0, "CBaseCubemap size");

CBaseCubemap::~CBaseCubemap() {}

// ============================================================================
// Shared CBaseEntity / CBaseModelEntity bases for 5-9
// ============================================================================
class IGlowResourceSystem {
public:
    virtual void GlowSlot00() {} virtual void GlowSlot01() {}
    virtual void GlowSlot02() {} virtual void GlowSlot03() {}
    virtual void GlowSlot04() {} virtual void GlowSlot05() {}
    virtual void GlowSlot06() {} virtual void GlowSlot07() {}
    virtual void GlowSlot08() {} virtual void GlowSlot09() {}
    virtual void GlowSlot10() {} virtual void GlowSlot11() {}
    virtual void GlowSlot12() {} virtual void GlowSlot13() {}
    virtual void GlowSlot14() {} virtual void GlowSlot15() {}
    virtual void GlowSlot16() {}
    virtual void ReleaseGlowObject(void* pObj); // slot 17 (+0x88)
};
extern IGlowResourceSystem* g_pGlowResourceSystem; // src: server.dll:0x1254468

class CCollisionProperty {
public:
    virtual void CollisionSlot0() {}
    virtual ~CCollisionProperty() {}
    uint64_t m_aCollisionFields[(0xa8 - 8) / 8];
};
static_assert(sizeof(CCollisionProperty) == 0xa8, "CCollisionProperty size");

class CGlowProperty {
public:
    virtual void GlowPropSlot0() {}
    virtual ~CGlowProperty() {
        if (m_bGlowing) {
            m_bGlowing = false;
        }
        void* pObjB = m_pGlowObjB;
        m_pGlowObjB = nullptr;
        if (pObjB) {
            g_pGlowResourceSystem->ReleaseGlowObject(pObjB);
        }
        void* pObjA = m_pGlowObjA;
        m_pGlowObjA = nullptr;
        if (pObjA) {
            g_pGlowResourceSystem->ReleaseGlowObject(pObjA);
        }
    }

    uint64_t m_ullGlow08;
    uint64_t m_ullGlow10;
    uint64_t m_ullGlow18;
    void* m_pGlowObjA;
    void* m_pGlowObjB;
    uint64_t m_ullGlow30;
    uint64_t m_ullGlow38;
    bool m_bGlowFlag40;
    bool m_bGlowing;
    uint64_t m_ullGlow48;
    uint64_t m_ullGlow50;
};
static_assert(sizeof(CGlowProperty) == 0x58, "CGlowProperty size");

class CBaseEntity {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CBaseModelEntity : public CBaseEntity {
public:
    virtual ~CBaseModelEntity() {}

    uint64_t m_aModelPrefix[(0x4a8 - 0x440) / 8];
    CCollisionProperty m_Collision;
    CGlowProperty m_Glow;
    uint64_t m_aModelSuffix[(0x638 - 0x5a8) / 8];
};
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

// ============================================================================
// 5. server.dll:0x902470 (406 B) — CPointSpotlight::??_G (sizeof 0x6d8)
// ============================================================================
class CPointSpotlight : public CBaseModelEntity {
public:
    uint64_t m_aSpotPrefix[(0x660 - 0x638) / 8];
    CServerStrongHandle m_hSpotlightMaterial; // +0x660
    uint64_t m_aSpotMid[(0x688 - 0x668) / 8];
    CEntityIOOutput m_OnLightOn;              // +0x688
    CEntityIOOutput m_OnLightOff;             // +0x6b0
};
static_assert(offsetof(CPointSpotlight, m_hSpotlightMaterial) == 0x660, "m_hSpotlightMaterial");
static_assert(offsetof(CPointSpotlight, m_OnLightOn) == 0x688, "m_OnLightOn");
static_assert(offsetof(CPointSpotlight, m_OnLightOff) == 0x6b0, "m_OnLightOff");
static_assert(sizeof(CPointSpotlight) == 0x6d8, "CPointSpotlight size");

// ============================================================================
// 6. server.dll:0x3b85c0 (306 B) — CEnvSky::??_G (sizeof 0x680)
// ============================================================================
class CEnvSky : public CBaseModelEntity {
public:
    virtual ~CEnvSky();
    CServerStrongHandle m_hSkyMaterial;       // +0x638
    uint64_t m_aSkySuffix[(0x680 - 0x640) / 8];
};
static_assert(offsetof(CEnvSky, m_hSkyMaterial) == 0x638, "m_hSkyMaterial");
static_assert(sizeof(CEnvSky) == 0x680, "CEnvSky size");
CEnvSky::~CEnvSky() {}

// ============================================================================
// 7. server.dll:0x762e30 (296 B) — CParticleSystem::??_G (sizeof 0xa98)
// ============================================================================
class CParticleSystem : public CBaseModelEntity {
public:
    uint64_t m_aParticlePrefix[(0x748 - 0x638) / 8];
    CServerStrongHandle m_hEffectIndex;       // +0x748
    uint64_t m_aParticleSuffix[(0xa98 - 0x750) / 8];
};
static_assert(offsetof(CParticleSystem, m_hEffectIndex) == 0x748, "m_hEffectIndex");
static_assert(sizeof(CParticleSystem) == 0xa98, "CParticleSystem size");

// ============================================================================
// 8. server.dll:0x82db90 (227 B) — CEnvBeam::??_G (sizeof 0x780)
// ============================================================================
class CBaseBeamEntity {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseBeamEntity(); // src: server.dll:0x7f4310

    uint64_t m_aBeamFields[(0x6e0 - 8) / 8];
};
static_assert(sizeof(CBaseBeamEntity) == 0x6e0, "CBaseBeamEntity size");

class CEnvBeam : public CBaseBeamEntity {
public:
    CServerStrongHandle m_hNoiseMaterial;     // +0x6e0
    uint64_t m_aEnvBeamMid[(0x758 - 0x6e8) / 8];
    CEntityIOOutput m_OnTouchedByEntity;      // +0x758
};
static_assert(offsetof(CEnvBeam, m_hNoiseMaterial) == 0x6e0, "m_hNoiseMaterial");
static_assert(offsetof(CEnvBeam, m_OnTouchedByEntity) == 0x758, "m_OnTouchedByEntity");
static_assert(sizeof(CEnvBeam) == 0x780, "CEnvBeam size");

// ============================================================================
// 9. server.dll:0x3d3ac0 (252 B) — CPostProcessingVolume::??_G (sizeof 0x820)
// ============================================================================
class IGameEventManager2 {
public:
    virtual void EventSlot0() = 0; virtual void EventSlot1() = 0;
    virtual void EventSlot2() = 0; virtual void EventSlot3() = 0;
    virtual void EventSlot4() = 0;
    virtual void RemoveListener(void* pListener) = 0; // +0x28
};
extern IGameEventManager2* g_pGameEventManager; // src: server.dll:0x12b3870

class CBaseTrigger {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseTrigger(); // src: server.dll:0x3a36f0

    uint64_t m_aTriggerFields[(0x7e0 - 8) / 8];
};
static_assert(sizeof(CBaseTrigger) == 0x7e0, "CBaseTrigger size");

class IGameEventListener2 {
public:
    virtual void FireGameEvent(void* pEvent) {}
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    virtual ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager) {
                g_pGameEventManager->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }

    bool m_bRegisteredForEvents; // +0x08
    uint8_t m_aEventFlags[7];
};
static_assert(sizeof(CGameEventListener) == 0x10, "CGameEventListener size");

class CPostProcessingVolume : public CBaseTrigger, public CGameEventListener {
public:
    virtual ~CPostProcessingVolume();
    CServerStrongHandle m_hPostSettings;           // +0x7f0
    uint64_t m_aVolumeTail[(0x820 - 0x7f8) / 8];
};
static_assert(offsetof(CPostProcessingVolume, m_hPostSettings) == 0x7f0, "m_hPostSettings");
static_assert(sizeof(CPostProcessingVolume) == 0x820, "CPostProcessingVolume size");
CPostProcessingVolume::~CPostProcessingVolume() {}

void ConstructWave45Entities(void* pMem)
{
    new (pMem) CBaseCubemap();
    new (pMem) CPointSpotlight();
    new (pMem) CEnvSky();
    new (pMem) CParticleSystem();
    new (pMem) CEnvBeam();
    new (pMem) CPostProcessingVolume();
}
