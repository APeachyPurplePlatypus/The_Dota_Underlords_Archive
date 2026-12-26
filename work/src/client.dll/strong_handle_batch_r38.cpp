// src: RTTI (.?AVC_EnvLightProbeVolume@@, .?AVC_EnvCubemap@@, .?AVC_EnvCombinedLightProbeVolume@@,
//      .?AVCPanoramaWorldPanel@@, .?AVCBaseWorldPanel@@) + guess for unnamed record types
// Targets (client.dll, /GL LTCG, 14.29.30148):
//   0x1ede20 (633 B) - StrongHandleTripletRec::operator=
//   0x1d49e0 (359 B) - StrongHandlePairRec::operator=
//   0x29e760 (294 B) - StrongHandleArrayOwner::~StrongHandleArrayOwner
//   0x2864a0 (252 B) - StrongHandleOwnedBuf::~StrongHandleOwnedBuf
//   0x275fb0 (682 B) - C_EnvLightProbeVolume::PostDataUpdate
//   0x275dd0 (397 B) - C_EnvLightProbeVolume::~C_EnvLightProbeVolume
//   0x26b450 (468 B) - C_EnvCubemap::PostDataUpdate
//   0x26b330 (197 B) - C_EnvCubemap::~C_EnvCubemap
//   0x265750 (528 B) - C_EnvCombinedLightProbeVolume::~C_EnvCombinedLightProbeVolume
//   0x075550 (250 B) - CBaseWorldPanel::Cleanup
//   0x077a80 (239 B) - CPanoramaWorldPanel::~CPanoramaWorldPanel

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/interfaces/iscenesystem.h"
#include "source2/tier0_memalloc.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

struct ResourceBinding_t {
    void* m_pData;          // +0x00
    uint64_t m_nName;       // +0x08
    uint32_t m_nFlags;      // +0x10
    uint32_t m_nReserved14; // +0x14
    // volatile: atomic refcount updated by lock inc/dec dword ptr [rxx+0x18]
    volatile long m_nRefs;  // +0x18
};

struct IResourceHandleUtils {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void DestroyResource(const ResourceBinding_t* pBinding) = 0; // +0x10
    virtual void OnAcquireHandle(const ResourceBinding_t* pBinding, int nMode, const ResourceBinding_t** ppBinding) = 0; // +0x18
    virtual void OnReleaseHandle(const ResourceBinding_t* pBinding, int nMode, const ResourceBinding_t** ppBinding) = 0; // +0x20
};

extern IResourceHandleUtils* g_pResourceHandleUtils; // src: client.dll:0x111bc68

struct IRefObject {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Release() = 0; // +0x20
};

struct StrongResourceHandle_t {
    const ResourceBinding_t* m_pBinding; // +0x00

    ~StrongResourceHandle_t() {
        Release();
    }

    void Release() {
        const ResourceBinding_t* pBinding = m_pBinding;
        if (pBinding && g_pResourceHandleUtils) {
            if (pBinding->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnReleaseHandle(pBinding, 2, &m_pBinding);
                pBinding = m_pBinding;
            }
            _InterlockedDecrement(&const_cast<ResourceBinding_t*>(pBinding)->m_nRefs);
            if (g_pResourceHandleUtils && m_pBinding->m_nRefs == 0) {
                g_pResourceHandleUtils->DestroyResource(m_pBinding);
            }
            m_pBinding = nullptr;
        }
    }

    void SetNoAlias(const StrongResourceHandle_t& other) {
        const ResourceBinding_t* pBinding = m_pBinding;
        if (pBinding && g_pResourceHandleUtils) {
            if (pBinding->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnReleaseHandle(pBinding, 2, &m_pBinding);
                pBinding = m_pBinding;
            }
            _InterlockedDecrement(&const_cast<ResourceBinding_t*>(pBinding)->m_nRefs);
            if (g_pResourceHandleUtils && m_pBinding->m_nRefs == 0) {
                g_pResourceHandleUtils->DestroyResource(m_pBinding);
            }
        }
        const ResourceBinding_t* pNew = other.m_pBinding;
        m_pBinding = pNew;
        if (pNew) {
            if (pNew->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnAcquireHandle(pNew, 2, &m_pBinding);
                pNew = m_pBinding;
            }
            _InterlockedIncrement(&const_cast<ResourceBinding_t*>(pNew)->m_nRefs);
        }
    }

    StrongResourceHandle_t& operator=(const StrongResourceHandle_t& other) {
        const ResourceBinding_t* pNew = other.m_pBinding;
        if (m_pBinding && g_pResourceHandleUtils) {
            if (m_pBinding->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnReleaseHandle(m_pBinding, 2, &m_pBinding);
            }
            _InterlockedDecrement(&const_cast<ResourceBinding_t*>(m_pBinding)->m_nRefs);
            if (g_pResourceHandleUtils && m_pBinding->m_nRefs == 0) {
                g_pResourceHandleUtils->DestroyResource(m_pBinding);
            }
        }
        m_pBinding = pNew;
        if (pNew) {
            if (pNew->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnAcquireHandle(pNew, 2, &m_pBinding);
                pNew = m_pBinding;
            }
            _InterlockedIncrement(&const_cast<ResourceBinding_t*>(pNew)->m_nRefs);
        }
        return *this;
    }
};
static_assert(sizeof(StrongResourceHandle_t) == 0x08, "StrongResourceHandle_t");

// ============================================================================
// 1. client.dll:0x1ede20 (633 B) - StrongHandleTripletRec::operator=
// ============================================================================
// src: guess - record holding 3 StrongResourceHandle_t fields at +0x18/+0x30/+0x48
struct StrongHandleTripletRec {
    uint32_t m_a0;
    uint32_t m_a1;
    uint32_t m_a2;
    uint32_t m_a3;
    uint32_t m_a4;
    StrongResourceHandle_t m_h0; // +0x18
    uint32_t m_b0;
    uint32_t m_b1;
    uint32_t m_b2;
    uint32_t m_b3;
    StrongResourceHandle_t m_h1; // +0x30
    uint32_t m_c0;
    uint32_t m_c1;
    uint32_t m_c2;
    uint32_t m_c3;
    StrongResourceHandle_t m_h2; // +0x48
    uint32_t m_d0;
    uint32_t m_d1;
    uint32_t m_d2;
    uint32_t m_d3;
    uint32_t m_d4;
    uint32_t m_d5;
    uint32_t m_d6;
    uint32_t m_d7;
    uint32_t m_d8;
    uint32_t m_d9;
    uint32_t m_d10;
    uint8_t m_bFlag; // +0x7c

    StrongHandleTripletRec& operator=(const StrongHandleTripletRec& other);
};
static_assert(offsetof(StrongHandleTripletRec, m_h0) == 0x18, "m_h0");
static_assert(offsetof(StrongHandleTripletRec, m_h1) == 0x30, "m_h1");
static_assert(offsetof(StrongHandleTripletRec, m_h2) == 0x48, "m_h2");
static_assert(offsetof(StrongHandleTripletRec, m_bFlag) == 0x7c, "m_bFlag");

StrongHandleTripletRec& StrongHandleTripletRec::operator=(const StrongHandleTripletRec& other) {
    m_a0 = other.m_a0;
    m_a1 = other.m_a1;
    m_a2 = other.m_a2;
    m_a3 = other.m_a3;
    m_a4 = other.m_a4;
    m_h0 = other.m_h0;
    m_b0 = other.m_b0;
    m_b1 = other.m_b1;
    m_b2 = other.m_b2;
    m_b3 = other.m_b3;
    m_h1 = other.m_h1;
    m_c0 = other.m_c0;
    m_c1 = other.m_c1;
    m_c2 = other.m_c2;
    m_c3 = other.m_c3;
    m_h2 = other.m_h2;
    m_d0 = other.m_d0;
    m_d1 = other.m_d1;
    m_d2 = other.m_d2;
    m_d3 = other.m_d3;
    m_d4 = other.m_d4;
    m_d5 = other.m_d5;
    m_d6 = other.m_d6;
    m_d7 = other.m_d7;
    m_d8 = other.m_d8;
    m_d9 = other.m_d9;
    m_d10 = other.m_d10;
    m_bFlag = other.m_bFlag;
    return *this;
}

// ============================================================================
// 2. client.dll:0x1d49e0 (359 B) - StrongHandlePairRec::operator=
// ============================================================================
// src: guess - record holding 2 StrongResourceHandle_t fields at +0x00/+0x08
struct StrongHandlePairRec {
    StrongResourceHandle_t m_h0; // +0x00
    StrongResourceHandle_t m_h1; // +0x08
    uint32_t m_d0;               // +0x10
    uint32_t m_d1;               // +0x14
    uint32_t m_d2;               // +0x18
    uint32_t m_d3;               // +0x1c

    StrongHandlePairRec& operator=(const StrongHandlePairRec& other);
};
static_assert(sizeof(StrongHandlePairRec) == 0x20, "StrongHandlePairRec");

StrongHandlePairRec& StrongHandlePairRec::operator=(const StrongHandlePairRec& other) {
    m_h0 = other.m_h0;
    m_h1 = other.m_h1;
    m_d0 = other.m_d0;
    m_d1 = other.m_d1;
    m_d2 = other.m_d2;
    m_d3 = other.m_d3;
    return *this;
}

// ============================================================================
// 3. client.dll:0x29e760 (294 B) - StrongHandleArrayOwner::~StrongHandleArrayOwner
// ============================================================================
struct StrongHandleArrayParent {
    ~StrongHandleArrayParent(); // src: client.dll:0x5fea50
    uint64_t m_aBase[0x700 / 8];
};

// src: guess - object with 12-handle array + owned resource destroyed before base
struct StrongHandleArrayOwner : public StrongHandleArrayParent {
    StrongResourceHandle_t m_hBase;        // +0x700
    uint64_t m_aGap708[0x78 / 8];          // +0x708..+0x77f
    StrongResourceHandle_t m_hSlots[12];   // +0x780..+0x7df
    uint64_t m_aGap7E0[0x28 / 8];          // +0x7e0..+0x807
    CSceneObject* m_pOwned;                     // +0x808

    ~StrongHandleArrayOwner() {
        CSceneObject* pOwned = m_pOwned;
        m_pOwned = nullptr;
        if (pOwned) {
            g_pSceneSystem->DeleteSceneObject(pOwned);
        }
    }
};
static_assert(offsetof(StrongHandleArrayOwner, m_hBase) == 0x700, "m_hBase");
static_assert(offsetof(StrongHandleArrayOwner, m_hSlots) == 0x780, "m_hSlots");
static_assert(offsetof(StrongHandleArrayOwner, m_pOwned) == 0x808, "m_pOwned");

void DestroyStrongHandleArrayOwner(StrongHandleArrayOwner* p) {
    p->~StrongHandleArrayOwner();
}

// ============================================================================
// 4. client.dll:0x2864a0 (252 B) - StrongHandleOwnedBuf::~StrongHandleOwnedBuf
// ============================================================================
// src: guess - struct with heap buffer (+0x20) and StrongResourceHandle_t (+0x28)
struct StrongHandleOwnedBuf {
    uint64_t m_aHead[4];           // +0x00..+0x1f
    void* m_pBuffer;               // +0x20
    StrongResourceHandle_t m_hRes; // +0x28

    ~StrongHandleOwnedBuf() {
        m_hRes.Release();
        if (m_pBuffer) {
            g_pMemAlloc->Free(m_pBuffer);
        }
    }
};
static_assert(offsetof(StrongHandleOwnedBuf, m_pBuffer) == 0x20, "m_pBuffer");
static_assert(offsetof(StrongHandleOwnedBuf, m_hRes) == 0x28, "m_hRes");

void DestroyStrongHandleOwnedBuf(StrongHandleOwnedBuf* p) {
    p->~StrongHandleOwnedBuf();
}

// ============================================================================
// 5-9. env_cubemap.cpp family (0x275fb0, 0x275dd0, 0x26b450, 0x26b330, 0x265750)
// ============================================================================
struct CEntityIdentity {
    uint64_t m_n00;
    uint64_t m_n08;
    uint32_t m_EHandle;        // +0x10
    uint32_t m_n14;
    uint64_t m_n18;
    const char* m_pszClassname; // +0x20
    uint64_t m_n28;
    uint32_t m_flags;          // +0x30
};

class IHandleEntity { public: virtual ~IHandleEntity() {} };
class IPredictionCopyable { public: virtual void Pred0() = 0; };
class IParticlePropertyOuter { public: virtual void Part0() = 0; };
class IToolObject { public: virtual ~IToolObject() {} };

// src: RTTI (.?AVC_BaseEntity@@) client.dll:0x7c4ba0 / 0x7c5380
class C_BaseEntity : public IHandleEntity {
public:
    ~C_BaseEntity() override;
    void PostDataUpdateBase(); // src: client.dll:0x7c5380

    uint64_t m_n08;             // +0x08
    CEntityIdentity* m_pEntity; // +0x10
    uint64_t m_a18[4];          // +0x18..+0x37
};

class C_EnvEntityBase : public C_BaseEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint64_t m_a48[0x490 / 8]; // +0x48..+0x4d7
};
static_assert(sizeof(C_EnvEntityBase) == 0x4d8, "C_EnvEntityBase");

// src: RTTI (.?AVCBaseLightProbeVolume@@)
class CBaseLightProbeVolume : public IToolObject {
public:
    ~CBaseLightProbeVolume() override; // src: client.dll:0x273320
    void UpdateLightProbe();          // src: client.dll:0x2b36a0

    uint64_t m_n08;                // +0x08
    StrongResourceHandle_t m_h0;   // +0x10 (entity +0x4e8)
    StrongResourceHandle_t m_h1;   // +0x18 (entity +0x4f0)
    StrongResourceHandle_t m_h2;   // +0x20 (entity +0x4f8)
    uint32_t m_d00;                // +0x28 (+0x500)
    uint32_t m_d04;                // +0x2c (+0x504)
    uint32_t m_d08;                // +0x30 (+0x508)
    uint32_t m_d0c;                // +0x34 (+0x50c)
    uint32_t m_d10;                // +0x38 (+0x510)
    uint32_t m_d14;                // +0x3c (+0x514)
    uint64_t m_q18;                // +0x40 (+0x518)
    uint8_t m_b20;                 // +0x48 (+0x520)
    uint32_t m_d24;                // +0x4c (+0x524)
    uint32_t m_d28;                // +0x50 (+0x528)
    uint32_t m_d2c;                // +0x54 (+0x52c)
    uint8_t m_b30;                 // +0x58 (+0x530)
    uint8_t m_aGap34[0x10];        // +0x5c..+0x6b
    uint32_t m_nRefEHandle;        // +0x6c (+0x544)
    uint64_t m_aTail[0x70 / 8];    // +0x70..+0xdf
};
static_assert(sizeof(CBaseLightProbeVolume) == 0xe0, "CBaseLightProbeVolume");

// src: RTTI (.?AVCBaseCubemap@@)
class CBaseCubemap : public IToolObject {
public:
    ~CBaseCubemap() override; // src: client.dll:0x2688b0
    void UpdateCubemap();    // src: client.dll:0x269680

    uint64_t m_n08;                // +0x08
    StrongResourceHandle_t m_hCube; // +0x10 (entity +0x4e8)
    uint8_t m_bEnabled;            // +0x18 (+0x4f0)
    uint32_t m_d1C;                // +0x1c (+0x4f4)
    uint32_t m_d20;                // +0x20 (+0x4f8)
    uint32_t m_d24;                // +0x24 (+0x4fc)
    uint32_t m_d28;                // +0x28 (+0x500)
    uint32_t m_d2C;                // +0x2c (+0x504)
    uint32_t m_d30;                // +0x30 (+0x508)
    uint32_t m_d34;                // +0x34 (+0x50c)
    uint64_t m_q38;                // +0x38 (+0x510)
    uint8_t m_b40;                 // +0x40 (+0x518)
    uint32_t m_d44;                // +0x44 (+0x51c)
    uint32_t m_d48;                // +0x48 (+0x520)
    uint32_t m_d4C;                // +0x4c (+0x524)
    uint32_t m_d50;                // +0x50 (+0x528)
    uint32_t m_d54;                // +0x54 (+0x52c)
    uint8_t m_b58;                 // +0x58 (+0x530)
    uint8_t m_b59;                 // +0x59 (+0x531)
    uint32_t m_nIsBox;             // +0x5c (+0x534)
    uint64_t m_aTail[0x80 / 8];    // +0x60..+0xdf
};
static_assert(sizeof(CBaseCubemap) == 0xe0, "CBaseCubemap");

// src: RTTI (.?AVC_EnvLightProbeVolume@@)
class C_EnvLightProbeVolume : public C_EnvEntityBase, public CBaseLightProbeVolume {
public:
    ~C_EnvLightProbeVolume() override;
    void PostDataUpdate();

    uint64_t m_aMid[0xee0 / 8];     // +0x5b8..+0x1497
    StrongResourceHandle_t m_hNet0; // +0x1498
    StrongResourceHandle_t m_hNet1; // +0x14a0
    StrongResourceHandle_t m_hNet2; // +0x14a8
    uint32_t m_netD00;              // +0x14b0
    uint32_t m_netD04;              // +0x14b4
    uint32_t m_netD08;              // +0x14b8
    uint32_t m_netD0c;              // +0x14bc
    uint32_t m_netD10;              // +0x14c0
    uint32_t m_netD14;              // +0x14c4
    uint64_t m_netQ18;              // +0x14c8
    uint8_t m_netB20;               // +0x14d0
    uint32_t m_netD24;              // +0x14d4
    uint32_t m_netD28;              // +0x14d8
    uint32_t m_netD2c;              // +0x14dc
    uint8_t m_netB30;               // +0x14e0
};
static_assert(offsetof(C_EnvLightProbeVolume, m_hNet0) == 0x1498, "m_hNet0");
static_assert(offsetof(C_EnvLightProbeVolume, m_netB30) == 0x14e0, "m_netB30");

C_EnvLightProbeVolume::~C_EnvLightProbeVolume() {}

void C_EnvLightProbeVolume::PostDataUpdate() {
    PostDataUpdateBase();
    m_h0.SetNoAlias(m_hNet0);
    m_h1.SetNoAlias(m_hNet1);
    m_h2.SetNoAlias(m_hNet2);
    m_d00 = m_netD00;
    m_d04 = m_netD04;
    m_d08 = m_netD08;
    m_d0c = m_netD0c;
    m_d10 = m_netD10;
    m_d14 = m_netD14;
    m_q18 = m_netQ18;
    m_b20 = m_netB20;
    m_d24 = m_netD24;
    m_d28 = m_netD28;
    m_d2c = m_netD2c;
    m_b30 = m_netB30;
    if (m_pEntity) {
        uint32_t h = m_pEntity->m_EHandle;
        uint32_t nSerial = (h >> 15) - (m_pEntity->m_flags & 1u);
        uint32_t nEntry = (h == 0xFFFFFFFFu) ? 0x7FFFu : (h & 0x7FFFu);
        m_nRefEHandle = (nSerial << 15) | nEntry;
    } else {
        m_nRefEHandle = 0xFFFFFFFFu;
    }
    UpdateLightProbe();
}

// src: RTTI (.?AVC_EnvCubemap@@)
class C_EnvCubemap : public C_EnvEntityBase, public CBaseCubemap {
public:
    ~C_EnvCubemap() override;
    void PostDataUpdate();

    StrongResourceHandle_t m_hNet; // +0x5b8
    uint8_t m_netEnabled;          // +0x5c0
    uint32_t m_netD1C;             // +0x5c4
    uint32_t m_netD20;             // +0x5c8
    uint32_t m_netD24;             // +0x5cc
    uint32_t m_netD28;             // +0x5d0
    uint32_t m_netD2C;             // +0x5d4
    uint32_t m_netD30;             // +0x5d8
    uint32_t m_netD34;             // +0x5dc
    uint64_t m_netQ38;             // +0x5e0
    uint8_t m_netB40;              // +0x5e8
    uint32_t m_netD44;             // +0x5ec
    uint32_t m_netD48;             // +0x5f0
    uint32_t m_netD4C;             // +0x5f4
    uint32_t m_netD50;             // +0x5f8
    uint32_t m_netD54;             // +0x5fc
    uint8_t m_netB58;              // +0x600
    uint8_t m_netB59;              // +0x601
};
static_assert(offsetof(C_EnvCubemap, m_hNet) == 0x5b8, "m_hNet");
static_assert(offsetof(C_EnvCubemap, m_netB59) == 0x601, "m_netB59");

C_EnvCubemap::~C_EnvCubemap() {}

void C_EnvCubemap::PostDataUpdate() {
    PostDataUpdateBase();
    m_hCube.SetNoAlias(m_hNet);
    m_bEnabled = m_netEnabled;
    const char* pszBox = "env_cubemap_box";
    m_d1C = m_netD1C;
    m_d20 = m_netD20;
    m_d24 = m_netD24;
    m_d28 = m_netD28;
    m_d2C = m_netD2C;
    m_d30 = m_netD30;
    m_d34 = m_netD34;
    m_q38 = m_netQ38;
    m_b40 = m_netB40;
    m_d44 = m_netD44;
    m_d4C = m_netD4C;
    m_d48 = m_netD48;
    m_d50 = m_netD50;
    m_d54 = m_netD54;
    m_b58 = m_netB58;
    m_b59 = m_netB59;
    const char* pszClass = m_pEntity->m_pszClassname ? m_pEntity->m_pszClassname : "";
    bool bIsBox = (strcmp(pszClass, pszBox) == 0) ||
                  (V_stricmp_fast(pszClass, "env_combined_light_probe_volume") == 0);
    m_nIsBox = bIsBox ? 1u : 0u;
    UpdateCubemap();
}

// src: RTTI (.?AVC_EnvCombinedLightProbeVolume@@)
class C_EnvCombinedLightProbeVolume : public C_EnvEntityBase, public CBaseCubemap, public CBaseLightProbeVolume {
public:
    ~C_EnvCombinedLightProbeVolume() override;
    uint64_t m_aMid[0xee8 / 8];     // +0x698..+0x157f
    StrongResourceHandle_t m_hNet0; // +0x1580
    uint64_t m_nGap1588;            // +0x1588
    StrongResourceHandle_t m_hNet1; // +0x1590
    StrongResourceHandle_t m_hNet2; // +0x1598
    StrongResourceHandle_t m_hNet3; // +0x15a0
};
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_hNet0) == 0x1580, "m_hNet0");
static_assert(offsetof(C_EnvCombinedLightProbeVolume, m_hNet3) == 0x15a0, "m_hNet3");

C_EnvCombinedLightProbeVolume::~C_EnvCombinedLightProbeVolume() {}

// ============================================================================
// 10-11. CBaseWorldPanel / CPanoramaWorldPanel (0x075550, 0x077a80)
// ============================================================================
class CBaseWorldPanel;
struct WorldPanelPtrVec {
    int m_Size;
    int m_nPad;
    CBaseWorldPanel** m_pData;
};
extern WorldPanelPtrVec g_WorldPanels; // src: client.dll:0x1143c68

struct WorldPanelSubA {
    ~WorldPanelSubA(); // src: client.dll:0x087430
    uint64_t m_aData[0x70 / 8];
};

struct WorldPanelSubB {
    ~WorldPanelSubB(); // src: client.dll:0x0876a0
    uint64_t m_aData[0x28 / 8];
};

// src: RTTI (.?AVCBaseWorldPanel@@)
class CBaseWorldPanel {
public:
    virtual ~CBaseWorldPanel() {
        Cleanup();
    }

    void Cleanup() {
        int idx = -1;
        for (int i = 0; i < g_WorldPanels.m_Size; ++i) {
            if (g_WorldPanels.m_pData[i] == this) {
                idx = i;
                break;
            }
        }
        if (idx != -1) {
            int numToMove = g_WorldPanels.m_Size - idx - 1;
            if (numToMove > 0) {
                memmove(&g_WorldPanels.m_pData[idx], &g_WorldPanels.m_pData[idx + 1],
                        static_cast<size_t>(numToMove) * sizeof(CBaseWorldPanel*));
            }
            --g_WorldPanels.m_Size;
        }
        CSceneObject* pOwned = m_pOwned;
        m_pOwned = nullptr;
        if (pOwned) {
            g_pSceneSystem->DeleteSceneObject(pOwned);
        }
        m_hRes.Release();
    }

    uint64_t m_aGap08[0x68 / 8];   // +0x08..+0x6f
    StrongResourceHandle_t m_hRes; // +0x70
    CSceneObject* m_pOwned;             // +0x78
};
static_assert(offsetof(CBaseWorldPanel, m_hRes) == 0x70, "m_hRes");
static_assert(offsetof(CBaseWorldPanel, m_pOwned) == 0x78, "m_pOwned");

// src: RTTI (.?AVCPanoramaWorldPanel@@)
class CPanoramaWorldPanel : public CBaseWorldPanel {
public:
    ~CPanoramaWorldPanel() override {
        if (m_pRefObj) {
            m_pRefObj->Release();
            m_pRefObj = nullptr;
        }
        m_pExtra = nullptr;
        Cleanup();
    }

    WorldPanelSubA m_SubA;  // +0x80..+0xef
    WorldPanelSubB m_SubB;  // +0xf0..+0x117
    IRefObject* m_pRefObj;  // +0x118
    void* m_pExtra;         // +0x120
};
static_assert(offsetof(CPanoramaWorldPanel, m_SubA) == 0x80, "m_SubA");
static_assert(offsetof(CPanoramaWorldPanel, m_SubB) == 0xf0, "m_SubB");
static_assert(offsetof(CPanoramaWorldPanel, m_pRefObj) == 0x118, "m_pRefObj");
static_assert(offsetof(CPanoramaWorldPanel, m_pExtra) == 0x120, "m_pExtra");
