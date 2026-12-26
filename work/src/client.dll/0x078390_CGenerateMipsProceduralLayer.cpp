// src: RTTI (.?AVCGenerateMipsProceduralLayer@@ in client.dll:0x078390, 165 B)
//      RTTI twin (.?AVCDotaBackgroundRenderer@@ in client.dll:0x75d950, 165 B)
//      RTTI base (.?AVIProceduralLayerRenderer@@, vtable client.dll:0xd08160)
// Canonical Source 2 CGenerateMipsProceduralLayer scalar deleting dtor (size 0x10).

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

struct MaterialBindingData {
    uint8_t m_aHead[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque resource binding header
    uint8_t m_nFlags;      // +0x10
    uint8_t m_aMid[0x07];  // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque padding
    // volatile: atomic refcount decremented via lock dec at client.dll:0x0783d3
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
            // volatile: atomic refcount decremented via lock dec at client.dll:0x0783d3
            _InterlockedDecrement(reinterpret_cast<volatile long*>(&m_pData->m_nRefCount));
            if (g_pResourceSystemMat && m_pData->m_nRefCount == 0) {
                g_pResourceSystemMat->FreeResource(m_pData);
            }
            m_pData = nullptr;
        }
    }
};

class IProceduralLayerRenderer {
public:
    virtual ~IProceduralLayerRenderer() {}
};

class CGenerateMipsProceduralLayer : public IProceduralLayerRenderer {
public:
    CStrongHandleMat m_hMat08; // +0x08

    CGenerateMipsProceduralLayer();
    ~CGenerateMipsProceduralLayer() override = default;
};
static_assert(offsetof(CGenerateMipsProceduralLayer, m_hMat08) == 0x08, "m_hMat08");
static_assert(sizeof(CGenerateMipsProceduralLayer) == 0x10, "CGenerateMipsProceduralLayer size");

// Emit implicit scalar deleting dtor (client.dll:0x078390, 165 B; twin 0x75d950)
CGenerateMipsProceduralLayer::CGenerateMipsProceduralLayer() {}
