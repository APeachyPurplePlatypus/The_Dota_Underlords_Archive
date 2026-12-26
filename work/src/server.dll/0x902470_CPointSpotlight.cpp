// src: RTTI (.?AVCPointSpotlight@@ in server.dll:0x902470, 406 B)
//      RTTI base (.?AVCBaseModelEntity@@, vtable server.dll:0xedfd78)
//      RTTI member (.?AVCCollisionProperty@@, vtable server.dll:0xf084a0)
//      RTTI member (.?AVCGlowProperty@@, vtable server.dll:0xf2a0c0)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
// Canonical Source 2 CPointSpotlight scalar deleting dtor (size 0x6d8).

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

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

class IResourceSystemSlot17 {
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
extern IResourceSystemSlot17* g_pResourceSystem; // src: server.dll:0x1254468

struct MaterialBindingData {
    uint8_t m_aHead[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque resource binding header
    uint8_t m_nFlags;      // +0x10
    uint8_t m_aMid[0x07];  // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque padding
    // volatile: atomic refcount decremented via lock dec at server.dll:0x90252d
    volatile int32_t m_nRefCount; // +0x18
};

class IResourceSystemMat {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void FreeResource(MaterialBindingData* pData) = 0; // +0x10
    virtual void Slot3() = 0;
    virtual void NotifyRelease(MaterialBindingData* pData, int32_t nMode, MaterialBindingData** ppHandle) = 0; // +0x20
};
extern IResourceSystemMat* g_pResourceSystemMat; // src: server.dll:0x1254368

struct CStrongHandleMat {
    MaterialBindingData* m_pData;
    ~CStrongHandleMat() {
        if (m_pData && g_pResourceSystemMat) {
            if (m_pData->m_nFlags & 0x20u) {
                g_pResourceSystemMat->NotifyRelease(m_pData, 2, &m_pData);
            }
            // volatile: atomic refcount decremented via lock dec at server.dll:0x90252d
            _InterlockedDecrement(reinterpret_cast<volatile long*>(&m_pData->m_nRefCount));
            if (g_pResourceSystemMat && m_pData->m_nRefCount == 0) {
                g_pResourceSystemMat->FreeResource(m_pData);
            }
            m_pData = nullptr;
        }
    }
};

struct CStrongHandleRaw {
    void* m_pBinding;
    ~CStrongHandleRaw() {
        void* p = m_pBinding;
        m_pBinding = nullptr;
        if (p) {
            g_pResourceSystem->CloseResourceHandle(p);
        }
    }
};

struct CEntityIOVariant {
    void* m_pHeapBuf;       // +0x00
    uint16_t m_nFieldType;  // +0x08
    uint16_t m_nFlags;      // +0x0a (bit 0 = heap allocated)
    uint32_t m_nPad0c;      // +0x0c

    ~CEntityIOVariant() {
        if (m_nFlags & 1u) {
            g_pMemAlloc->Free(m_pHeapBuf);
            m_nFlags &= static_cast<uint16_t>(~1u);
        }
        m_pHeapBuf = nullptr;
        m_nFieldType = 0;
    }
};
static_assert(sizeof(CEntityIOVariant) == 0x10, "CEntityIOVariant size");

class CCollisionProperty {
public:
    virtual void Placeholder() {}
    uint8_t m_aData[0xa0]; // +0x08..+0xa8 // RULE-EXCEPTION: filler-member, opaque CCollisionProperty fields
    ~CCollisionProperty() {}
};

class CGlowProperty {
public:
    virtual void Placeholder() {}
    uint8_t m_aHead08[0x18];       // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque CGlowProperty fields
    CStrongHandleRaw m_hMat20;     // +0x20 (+0x570)
    CStrongHandleRaw m_hMat28;     // +0x28 (+0x578)
    uint8_t m_aMid30[0x11];        // +0x30..+0x41 // RULE-EXCEPTION: filler-member, opaque CGlowProperty fields
    bool m_bFlashing;              // +0x41 (+0x591)
    uint8_t m_aTail42[0xce];       // +0x42..+0x110 // RULE-EXCEPTION: filler-member, opaque CGlowProperty tail

    ~CGlowProperty() {
        if (m_bFlashing) {
            m_bFlashing = false;
        }
    }
};

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint8_t m_aBase[0x4a0]; // +0x08..+0x4a8 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};

class CBaseModelEntity : public CBaseEntity {
public:
    CCollisionProperty m_Collision; // +0x4a8
    CGlowProperty m_Glow;           // +0x550

    ~CBaseModelEntity() override {}
};
static_assert(sizeof(CBaseModelEntity) == 0x660, "CBaseModelEntity size");

class CPointSpotlight : public CBaseModelEntity {
public:
    CStrongHandleMat m_hMat660; // +0x660
    uint8_t m_aMid668[0x38];    // +0x668..+0x6a0 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var6a0;  // +0x6a0
    uint8_t m_aMid6b0[0x18];    // +0x6b0..+0x6c8 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var6c8;  // +0x6c8

    CPointSpotlight();
    ~CPointSpotlight() override = default;
};
static_assert(offsetof(CPointSpotlight, m_hMat660) == 0x660, "m_hMat660");
static_assert(offsetof(CPointSpotlight, m_Var6a0) == 0x6a0, "m_Var6a0");
static_assert(offsetof(CPointSpotlight, m_Var6c8) == 0x6c8, "m_Var6c8");
static_assert(sizeof(CPointSpotlight) == 0x6d8, "CPointSpotlight size");

// Emit implicit scalar deleting dtor (server.dll:0x902470, 406 B)
CPointSpotlight::CPointSpotlight() {}
