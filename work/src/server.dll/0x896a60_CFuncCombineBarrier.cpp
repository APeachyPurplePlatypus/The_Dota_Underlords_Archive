// src: RTTI (.?AVCFuncCombineBarrier@@ in server.dll:0x896a60, 306 B)
//      RTTI base (.?AVCBaseModelEntity@@, vtable server.dll:0xedfd78)
//      RTTI member (.?AVCCollisionProperty@@, vtable server.dll:0xf084a0)
//      RTTI member (.?AVCGlowProperty@@, vtable server.dll:0xf2a0c0)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
// Canonical Source 2 CFuncCombineBarrier scalar deleting dtor (size 0x6a0).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

class ISceneSystem {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void CloseResourceHandle(void* pBinding) = 0; // +0x88
};
extern ISceneSystem* g_pSceneSystem; // src: server.dll:0x1254468 (SceneSystem_002)

template <typename T>
struct CServerUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CServerUtlMemory() { Purge(); }
};

template <typename T>
struct CServerUtlVector {
    int32_t m_Size;                // +0x00
    uint32_t m_nAlign04;           // +0x04
    CServerUtlMemory<T> m_Memory;  // +0x08

    ~CServerUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};

struct CStrongHandleRaw {
    void* m_pBinding;
    ~CStrongHandleRaw() {
        void* p = m_pBinding;
        m_pBinding = nullptr;
        if (p) {
            g_pSceneSystem->CloseResourceHandle(p);
        }
    }
};

class CCollisionProperty {
public:
    virtual void Placeholder() {}
    uint8_t m_aData[0xa0]; // +0x08..+0xa8 // RULE-EXCEPTION: filler-member, opaque CCollisionProperty fields
    ~CCollisionProperty() {}
};
static_assert(sizeof(CCollisionProperty) == 0xa8, "CCollisionProperty size");

class CGlowProperty {
public:
    virtual void Placeholder() {}
    uint8_t m_aHead08[0x18];       // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque CGlowProperty fields
    CStrongHandleRaw m_hMat20;     // +0x20 (+0x570)
    CStrongHandleRaw m_hMat28;     // +0x28 (+0x578)
    uint8_t m_aMid30[0x11];        // +0x30..+0x41 // RULE-EXCEPTION: filler-member, opaque CGlowProperty fields
    bool m_bFlashing;              // +0x41 (+0x591)
    uint8_t m_aTail42[0xe6];       // +0x42..+0x128 // RULE-EXCEPTION: filler-member, opaque CGlowProperty tail

    ~CGlowProperty() {
        if (m_bFlashing) {
            m_bFlashing = false;
        }
    }
};
static_assert(offsetof(CGlowProperty, m_hMat20) == 0x20, "m_hMat20");
static_assert(offsetof(CGlowProperty, m_hMat28) == 0x28, "m_hMat28");
static_assert(offsetof(CGlowProperty, m_bFlashing) == 0x41, "m_bFlashing");
static_assert(sizeof(CGlowProperty) == 0x128, "CGlowProperty size");

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint8_t m_aBase[0x4a0]; // +0x08..+0x4a8 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};
static_assert(sizeof(CBaseEntity) == 0x4a8, "CBaseEntity size");

class CBaseModelEntity : public CBaseEntity {
public:
    CCollisionProperty m_Collision; // +0x4a8
    CGlowProperty m_Glow;           // +0x550

    ~CBaseModelEntity() override {}
};
static_assert(offsetof(CBaseModelEntity, m_Collision) == 0x4a8, "m_Collision");
static_assert(offsetof(CBaseModelEntity, m_Glow) == 0x550, "m_Glow");
static_assert(sizeof(CBaseModelEntity) == 0x678, "CBaseModelEntity size");

class CFuncCombineBarrier : public CBaseModelEntity {
public:
    CServerUtlVector<int32_t> m_vec678; // +0x678
    uint8_t m_aTail690[0x10];           // +0x690..+0x6a0 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CFuncCombineBarrier();
    ~CFuncCombineBarrier() override = default;
};
static_assert(offsetof(CFuncCombineBarrier, m_vec678) == 0x678, "m_vec678");
static_assert(sizeof(CFuncCombineBarrier) == 0x6a0, "CFuncCombineBarrier size");

// Emit implicit scalar deleting dtor (server.dll:0x896a60, 306 B)
CFuncCombineBarrier::CFuncCombineBarrier() {}
