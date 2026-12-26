// src: RTTI (.?AVC_EnvCubemap@@, .?AVCBaseCubemap@@, .?AVC_BaseEntity@@)
// Target: client.dll:0x26b450 (468 B, /GL LTCG, 14.29.30148) - C_EnvCubemap::PostDataUpdate

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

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

struct StrongResourceHandle_t {
    const ResourceBinding_t* m_pBinding; // +0x00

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
};
static_assert(sizeof(StrongResourceHandle_t) == 0x08, "StrongResourceHandle_t");

// src: RTTI (.?AVCEntityIdentity@@)
struct CEntityIdentity {
    uint64_t m_n00;
    uint64_t m_n08;
    uint32_t m_EHandle;         // +0x10
    uint32_t m_n14;
    uint64_t m_n18;
    const char* m_pszClassname; // +0x20
    uint64_t m_n28;
    uint32_t m_flags;           // +0x30
};

class IHandleEntity {
public:
    virtual ~IHandleEntity() {}
};

// src: RTTI (.?AVCEntityInstance@@)
class CEntityInstance : public IHandleEntity {
public:
    uint64_t m_n08;             // +0x08
    CEntityIdentity* m_pEntity; // +0x10
    uint64_t m_a18[4];          // +0x18..+0x37
};

// src: RTTI (.?AVC_GameEntity@@)
class C_GameEntity : public CEntityInstance {
};

class IPredictionCopyable {
public:
    virtual void Pred0() = 0;
};

class IParticlePropertyOuter {
public:
    virtual void Part0() = 0;
};

class IToolObject {
public:
    virtual ~IToolObject() {}
};

// src: RTTI (.?AVC_BaseEntity@@)
class C_BaseEntity : public C_GameEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    ~C_BaseEntity() override; // src: client.dll:0x7c4ba0
    void PostDataUpdateBase(); // src: client.dll:0x7c5380

    uint64_t m_a48[0x490 / 8]; // +0x48..+0x4d7
};
static_assert(sizeof(C_BaseEntity) == 0x4d8, "C_BaseEntity");

// src: RTTI (.?AVCBaseCubemap@@)
class CBaseCubemap : public IToolObject {
public:
    ~CBaseCubemap() override; // src: client.dll:0x2688b0
    void UpdateCubemap();     // src: client.dll:0x269680

    uint64_t m_n08;                 // +0x08
    StrongResourceHandle_t m_hCube; // +0x10 (entity +0x4e8)
    uint8_t m_bEnabled;             // +0x18 (+0x4f0)
    uint32_t m_d1C;                 // +0x1c (+0x4f4)
    uint32_t m_d20;                 // +0x20 (+0x4f8)
    uint32_t m_d24;                 // +0x24 (+0x4fc)
    uint32_t m_d28;                 // +0x28 (+0x500)
    uint32_t m_d2C;                 // +0x2c (+0x504)
    uint32_t m_d30;                 // +0x30 (+0x508)
    uint32_t m_d34;                 // +0x34 (+0x50c)
    uint64_t m_q38;                 // +0x38 (+0x510)
    uint8_t m_b40;                  // +0x40 (+0x518)
    uint32_t m_d44;                 // +0x44 (+0x51c)
    uint32_t m_d48;                 // +0x48 (+0x520)
    uint32_t m_d4C;                 // +0x4c (+0x524)
    uint32_t m_d50;                 // +0x50 (+0x528)
    uint32_t m_d54;                 // +0x54 (+0x52c)
    uint8_t m_b58;                  // +0x58 (+0x530)
    uint8_t m_b59;                  // +0x59 (+0x531)
    uint32_t m_nIsBox;              // +0x5c (+0x534)
    uint64_t m_aTail[0x80 / 8];     // +0x60..+0xdf
};
static_assert(sizeof(CBaseCubemap) == 0xe0, "CBaseCubemap");

// src: RTTI (.?AVC_EnvCubemap@@)
class C_EnvCubemap : public C_BaseEntity, public CBaseCubemap {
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

void C_EnvCubemap::PostDataUpdate() {
    PostDataUpdateBase();
    m_hCube.SetNoAlias(m_hNet);
    m_bEnabled = m_netEnabled;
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
    if (strcmp(pszClass, "env_cubemap_box") == 0) {
        m_nIsBox = 1;
    } else {
        m_nIsBox = (V_stricmp_fast(pszClass, "env_combined_light_probe_volume") == 0) ? 1 : 0;
    }
    UpdateCubemap();
}
