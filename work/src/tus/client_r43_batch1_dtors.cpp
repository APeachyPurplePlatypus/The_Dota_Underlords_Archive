// src: RTTI (.?AVCProjectedTextureBase@@, .?AVCDebugOverlayGameSystem@@, .?AVCColorCorrectionMgr@@,
//      .?AVC_SceneEntity@@, .?AVC_PlayerResource@@, .?AVIGameSystem@@, .?AVIDebugVisualizer@@,
//      .?AVCGameEventListener@@, .?AVIGameEventListener2@@)
// client.dll r43 ??_G batch 1 (5 functions, 1,056 B, build 552)
//   0x7f4ab0 (212 B) — CProjectedTextureBase::??_G
//   0x6d9450 (185 B) — CDebugOverlayGameSystem::??_G
//   0x837ee0 (157 B) — CColorCorrectionMgr::??_G
//   0x803cf0 (296 B) — C_SceneEntity::??_G
//   0x7fe930 (206 B) — C_PlayerResource::??_G

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

class IMemAllocMinimal {
public:
    virtual void* Alloc(size_t nSize) = 0;       // +0x00
    virtual void* Realloc(void*, size_t) = 0;    // +0x08
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Slot20() = 0;
    virtual void Free(void* pMem) = 0;           // +0x28
};

extern "C" __declspec(dllimport) IMemAllocMinimal* g_pMemAlloc; // src: tier0.dll!g_pMemAlloc

template <class T>
struct SimpleUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    bool IsExternallyAllocated() const { return (m_nGrowSize & 0xc0000000) != 0; }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~SimpleUtlMemory() { Purge(); }
};

template <class T>
struct SimpleUtlVector {
    int32_t m_Size;               // +0x00
    uint32_t m_Pad04;             // +0x04 // RULE-EXCEPTION: filler-member, alignment before m_Memory
    SimpleUtlMemory<T> m_Memory;  // +0x08

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~SimpleUtlVector() {
        Purge();
    }
};
static_assert(sizeof(SimpleUtlVector<int>) == 0x18, "SimpleUtlVector size");

// ============================================================================
// 1. CProjectedTextureBase (client.dll:0x7f4ab0, 212 B, sizeof=0x1e8)
// ============================================================================
class IProjectedLightMgr {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void RemoveLight(void* pLight); // slot 19 (+0x98)
};

extern IProjectedLightMgr* g_pProjectedLightMgr; // src: client.dll:0x111bd50
extern long g_nProjectedLightCount;                // src: client.dll:0x1158738

class CProjectedTextureBase {
public:
    virtual ~CProjectedTextureBase();

    uint8_t m_Opaque08[0x188]; // +0x08..+0x190 // RULE-EXCEPTION: filler-member, opaque CProjectedTextureBase prefix
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTexture; // +0x190
    uint8_t m_Opaque198[0x40]; // +0x198..+0x1d8 // RULE-EXCEPTION: filler-member, opaque CProjectedTextureBase mid
    void* m_pLightHandle;      // +0x1d8
    uint64_t m_Opaque1e0;      // +0x1e0 // RULE-EXCEPTION: filler-member, opaque CProjectedTextureBase tail
};
static_assert(offsetof(CProjectedTextureBase, m_hTexture) == 0x190, "m_hTexture");
static_assert(offsetof(CProjectedTextureBase, m_pLightHandle) == 0x1d8, "m_pLightHandle");
static_assert(sizeof(CProjectedTextureBase) == 0x1e8, "CProjectedTextureBase size");

CProjectedTextureBase::~CProjectedTextureBase() {
    if (m_pLightHandle) {
        g_pProjectedLightMgr->RemoveLight(m_pLightHandle);
        m_pLightHandle = nullptr;
        _InterlockedDecrement(&g_nProjectedLightCount);
    }
}

// ============================================================================
// 2. CDebugOverlayGameSystem (client.dll:0x6d9450, 185 B, sizeof=0x68)
// ============================================================================
class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_Opaque08; // +0x08 // RULE-EXCEPTION: filler-member, opaque IGameSystem field
};

class IDebugVisualizer {
public:
    virtual ~IDebugVisualizer() {}
    uint64_t m_Opaque08; // +0x08 // RULE-EXCEPTION: filler-member, opaque IDebugVisualizer field
};

struct DebugOverlayEntry {
    int32_t m_nHandle;         // +0x00 (high bit set = unused)
    uint8_t m_Opaque04[0x20];  // +0x04..+0x24 // RULE-EXCEPTION: filler-member, opaque DebugOverlayEntry body
};
static_assert(sizeof(DebugOverlayEntry) == 0x24, "DebugOverlayEntry size");

struct DebugOverlayTable {
    DebugOverlayEntry* m_pMemory; // +0x00 (+0x28 overall)
    int32_t m_nAllocationCount;   // +0x08 (+0x30 overall)
    int32_t m_nGrowSize;          // +0x0c (+0x34 overall)
    int32_t m_nActiveCount;       // +0x10 (+0x38 overall)
    int32_t m_nPad14;             // +0x14 (+0x3c overall) // RULE-EXCEPTION: filler-member, alignment

    ~DebugOverlayTable() {
        int32_t nRemaining = m_nActiveCount;
        if (nRemaining) {
            DebugOverlayEntry* pMem = m_pMemory;
            for (int32_t i = m_nAllocationCount - 1; i >= 0; --i) {
                if (pMem[i].m_nHandle >= 0) {
                    pMem[i].m_nHandle = static_cast<int32_t>(0x80000000u);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nActiveCount = 0;
        }
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

class CDebugOverlayGameSystem : public IGameSystem, public IDebugVisualizer {
public:
    CDebugOverlayGameSystem();
    virtual ~CDebugOverlayGameSystem() = default;

    uint64_t m_Opaque20;          // +0x20 // RULE-EXCEPTION: filler-member, opaque state before +0x28
    DebugOverlayTable m_Overlays; // +0x28
    uint8_t m_Opaque40[0x28];     // +0x40..+0x68 // RULE-EXCEPTION: filler-member, opaque tail
};
static_assert(offsetof(CDebugOverlayGameSystem, m_Overlays) == 0x28, "m_Overlays");
static_assert(sizeof(CDebugOverlayGameSystem) == 0x68, "CDebugOverlayGameSystem size");

CDebugOverlayGameSystem::CDebugOverlayGameSystem() {}

// ============================================================================
// 3. CColorCorrectionMgr (client.dll:0x837ee0, 157 B, sizeof=0x38)
// ============================================================================
class CColorCorrectionMgr : public IGameSystem {
public:
    CColorCorrectionMgr();
    virtual ~CColorCorrectionMgr() = default;

    uint8_t m_Opaque10[0x10];             // +0x10..+0x20 // RULE-EXCEPTION: filler-member, opaque prefix before +0x20
    SimpleUtlVector<uint64_t> m_Entries;  // +0x20
};
static_assert(offsetof(CColorCorrectionMgr, m_Entries) == 0x20, "m_Entries");
static_assert(sizeof(CColorCorrectionMgr) == 0x38, "CColorCorrectionMgr size");

CColorCorrectionMgr::CColorCorrectionMgr() {}

// ============================================================================
// 4. C_SceneEntity (client.dll:0x803cf0, 296 B, sizeof=0x538)
// ============================================================================
class C_BaseEntityBase {
public:
    virtual ~C_BaseEntityBase(); // src: client.dll:0x7c4ba0
    uint8_t m_Opaque08[0x4d0]; // +0x08..+0x4d8 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity prefix
};

class C_SceneEntity : public C_BaseEntityBase {
public:
    C_SceneEntity();
    virtual ~C_SceneEntity() = default;

    uint8_t m_Opaque4d8[0x18];           // +0x4d8..+0x4f0 // RULE-EXCEPTION: filler-member, opaque scene state
    SimpleUtlVector<uint64_t> m_Vec4f0;  // +0x4f0
    uint8_t m_Opaque508[0x10];           // +0x508..+0x518 // RULE-EXCEPTION: filler-member, opaque scene mid
    SimpleUtlVector<uint64_t> m_Vec518;  // +0x518
    uint64_t m_Opaque530;                // +0x530 // RULE-EXCEPTION: filler-member, opaque scene tail
};
static_assert(offsetof(C_SceneEntity, m_Vec4f0) == 0x4f0, "m_Vec4f0");
static_assert(offsetof(C_SceneEntity, m_Vec518) == 0x518, "m_Vec518");
static_assert(sizeof(C_SceneEntity) == 0x538, "C_SceneEntity size");

C_SceneEntity::C_SceneEntity() {}

// ============================================================================
// 5. C_PlayerResource (client.dll:0x7fe930, 206 B, sizeof=0x998)
// ============================================================================
class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class IGameEventManager2Minimal {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void RemoveListener(IGameEventListener2* pListener); // slot 5 (+0x28)
};

extern IGameEventManager2Minimal* g_pGameEventManager2; // src: client.dll:0x118d6a0

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager2) {
                g_pGameEventManager2->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
    bool m_bRegisteredForEvents; // +0x08
};

class IGameResources {
public:
    virtual ~IGameResources() {}
};

class IPredictionCopyable {
public:
    virtual void PredictionCopyable_Slot0();
};

class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyOuter_Slot0();
};

class C_BaseEntity {
public:
    virtual ~C_BaseEntity(); // src: client.dll:0x7c4ba0
    uint8_t m_Opaque08[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque entity prefix
};

class C_BaseEntityPR : public C_BaseEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint8_t m_Opaque48[0x490]; // +0x48..+0x4d8 // RULE-EXCEPTION: filler-member, opaque entity body
};
static_assert(sizeof(C_BaseEntityPR) == 0x4d8, "C_BaseEntityPR size");

class C_PlayerResource;
extern C_PlayerResource* g_pPlayerResource; // src: client.dll:0x11420c8

class C_PlayerResource : public C_BaseEntityPR, public IGameResources, public CGameEventListener {
public:
    virtual ~C_PlayerResource();

    uint8_t m_Opaque4f0[0x4a8]; // +0x4f0..+0x998 // RULE-EXCEPTION: filler-member, opaque C_PlayerResource tail
};
static_assert(sizeof(C_PlayerResource) == 0x998, "C_PlayerResource size");

C_PlayerResource::~C_PlayerResource() {
    g_pPlayerResource = nullptr;
}
