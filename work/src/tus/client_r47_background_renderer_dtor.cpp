// src: RTTI (.?AVCDotaBackgroundRenderer@@)
// client.dll r47 (build 552):
//   0x75d950 (165 B) - CDotaBackgroundRenderer::??_G

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/resource_strong_handle.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

class IProceduralLayerRenderer {
public:
    virtual ~IProceduralLayerRenderer() {}
};

class CDotaBackgroundRenderer : public IProceduralLayerRenderer {
public:
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMaterial; // +0x08
    uint8_t m_Opaque10[0x40]; // +0x10..+0x50 // RULE-EXCEPTION: filler-member, opaque renderer tail

    CDotaBackgroundRenderer();
    virtual ~CDotaBackgroundRenderer() override = default;
};
static_assert(offsetof(CDotaBackgroundRenderer, m_hMaterial) == 0x08, "m_hMaterial");
static_assert(sizeof(CDotaBackgroundRenderer) == 0x50, "CDotaBackgroundRenderer size");

CDotaBackgroundRenderer::CDotaBackgroundRenderer() {}
