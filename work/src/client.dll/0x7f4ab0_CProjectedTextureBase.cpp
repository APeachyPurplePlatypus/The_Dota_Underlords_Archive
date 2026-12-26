// src: RTTI (.?AVCProjectedTextureBase@@ in client.dll:0x7f4ab0, 212 B)
// Canonical Source 2 CProjectedTextureBase scalar deleting dtor (size 0x1e8).

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

struct MaterialBindingData {
    uint8_t m_aHead[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque resource binding header
    uint8_t m_nFlags;      // +0x10
    uint8_t m_aMid[0x07];  // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque padding
    // volatile: atomic refcount decremented via lock dec at client.dll:0x7f4b2f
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
extern IResourceSystemMat* g_pResourceSystemMat; // src: client.dll:0x111bc68

struct CStrongHandleMat {
    MaterialBindingData* m_pData;
    ~CStrongHandleMat() {
        if (m_pData && g_pResourceSystemMat) {
            if (m_pData->m_nFlags & 0x20u) {
                g_pResourceSystemMat->NotifyRelease(m_pData, 2, &m_pData);
            }
            // volatile: atomic refcount decremented via lock dec at client.dll:0x7f4b2f
            _InterlockedDecrement(reinterpret_cast<volatile long*>(&m_pData->m_nRefCount));
            if (g_pResourceSystemMat && m_pData->m_nRefCount == 0) {
                g_pResourceSystemMat->FreeResource(m_pData);
            }
            m_pData = nullptr;
        }
    }
};

struct IClientShadowMgr {
    void* const* m_pVtbl;
    void DestroyShadow(void* pLight) {
        using Fn = void (*)(IClientShadowMgr*, void*);
        reinterpret_cast<Fn>(m_pVtbl[0x98 / 8])(this, pLight);
    }
};
extern IClientShadowMgr* g_pClientShadowMgr; // src: client.dll:0x111bd50
// volatile: atomic active-light count decremented via lock dec at client.dll:0x7f4af5
extern volatile int32_t g_nActiveProjectedTextures; // src: client.dll:0x1158738

class CProjectedTextureBase {
public:
    uint8_t m_aHead08[0x188];   // +0x08..+0x190 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CStrongHandleMat m_hMat190; // +0x190
    uint8_t m_aMid198[0x40];    // +0x198..+0x1d8 // RULE-EXCEPTION: filler-member, opaque scalar fields
    void* m_pLightHandle;       // +0x1d8
    uint8_t m_aTail1e0[0x08];   // +0x1e0..+0x1e8 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CProjectedTextureBase();
    virtual ~CProjectedTextureBase() {
        if (m_pLightHandle) {
            g_pClientShadowMgr->DestroyShadow(m_pLightHandle);
            m_pLightHandle = nullptr;
            // volatile: atomic active-light count decremented via lock dec at client.dll:0x7f4af5
            _InterlockedDecrement(reinterpret_cast<volatile long*>(&g_nActiveProjectedTextures));
        }
    }
};
static_assert(offsetof(CProjectedTextureBase, m_hMat190) == 0x190, "m_hMat190");
static_assert(offsetof(CProjectedTextureBase, m_pLightHandle) == 0x1d8, "m_pLightHandle");
static_assert(sizeof(CProjectedTextureBase) == 0x1e8, "CProjectedTextureBase size");

// Emit scalar deleting dtor (client.dll:0x7f4ab0, 212 B)
CProjectedTextureBase::CProjectedTextureBase() {}
