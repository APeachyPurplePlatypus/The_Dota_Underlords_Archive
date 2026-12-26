// src: RTTI (.?AVCEnvBeam@@ in server.dll:0x82db90, 227 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7f4310 (base beam dtor)
// Canonical Source 2 CEnvBeam scalar deleting dtor (size 0x780).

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

struct MaterialBindingData {
    uint8_t m_aHead[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque resource binding header
    uint8_t m_nFlags;      // +0x10
    uint8_t m_aMid[0x07];  // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque padding
    // volatile: atomic refcount decremented via lock dec at server.dll:0x82dc16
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
            // volatile: atomic refcount decremented via lock dec at server.dll:0x82dc16
            _InterlockedDecrement(reinterpret_cast<volatile long*>(&m_pData->m_nRefCount));
            if (g_pResourceSystemMat && m_pData->m_nRefCount == 0) {
                g_pResourceSystemMat->FreeResource(m_pData);
            }
            m_pData = nullptr;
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

class CBeam {
public:
    virtual ~CBeam(); // src: server.dll:0x7f4310
    uint8_t m_aBase[0x6d8]; // +0x08..+0x6e0 // RULE-EXCEPTION: filler-member, opaque CBeam prefix
};
static_assert(sizeof(CBeam) == 0x6e0, "CBeam size");

class CEnvBeam : public CBeam {
public:
    CStrongHandleMat m_hMat6e0; // +0x6e0
    uint8_t m_aMid6e8[0x88];    // +0x6e8..+0x770 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var770;  // +0x770

    CEnvBeam();
    ~CEnvBeam() override = default;
};
static_assert(offsetof(CEnvBeam, m_hMat6e0) == 0x6e0, "m_hMat6e0");
static_assert(offsetof(CEnvBeam, m_Var770) == 0x770, "m_Var770");
static_assert(sizeof(CEnvBeam) == 0x780, "CEnvBeam size");

// Emit implicit scalar deleting dtor (server.dll:0x82db90, 227 B)
CEnvBeam::CEnvBeam() {}
