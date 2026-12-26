// src: RTTI (.?AVCStylePropertyOpacityMask@panorama@@, .?AVCStyleProperty@panorama@@ in client.dll)
//      str "none" @ 0xd1bf00, " " @ 0xd296f0, "%f" @ 0xd78ad0
// Reconstructed Source 2 panorama::CStylePropertyOpacityMask methods (6 functions / 8 RVAs in client.dll, +1,145 B):
//   CStylePropertyOpacityMask::MarkDirtyIfNotDefault (0xb42ee0, 29 B),
//   CStylePropertyOpacityMask::BParseSubMask (0xb4f1a0, 192 B),
//   CStylePropertyOpacityMask::~CStylePropertyOpacityMask (0xb43590, 216 B),
//   CStylePropertyOpacityMask::CopyTo (0xb42df0, 216 B coalesced CHAININFO: 0xb42df0 + 0xb42e31 + 0xb42ebd),
//   CStylePropertyOpacityMask::GetValueAsString (0xb431a0, 241 B),
//   CStylePropertyOpacityMask::Interpolate (0xb42f00, 251 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_style_opacitymask.h"

namespace panorama {

// client.dll:0xb42ee0 (29 B)
void CStylePropertyOpacityMask::MarkDirtyIfNotDefault() {
    if (!BIsDefault()) {
        m_bDirty = true;
    }
}

// client.dll:0xb43590 (216 B, ??_GCStylePropertyOpacityMask@panorama@@UEAAPEAXI@Z)
CStylePropertyOpacityMask::~CStylePropertyOpacityMask() {
    if (m_pImage) {
        m_pImage->Release();
        m_pImage = nullptr;
    }
    if (m_pImageSub1) {
        m_pImageSub1->Release();
        m_pImageSub1 = nullptr;
    }
    if (m_pImageSub2) {
        m_pImageSub2->Release();
        m_pImageSub2 = nullptr;
    }
    if (m_pImageSub3) {
        m_pImageSub3->Release();
        m_pImageSub3 = nullptr;
    }
}

// client.dll:0xb42df0 (216 B coalesced CHAININFO: 0xb42df0 + 0xb42e31 + 0xb42ebd)
void CStylePropertyOpacityMask::CopyTo(CStylePropertyOpacityMask* pTarget) {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (pTarget->m_bDirty) {
        return;
    }
    pTarget->m_pImage = m_pImage;
    pTarget->m_strUrl = m_strUrl;
    pTarget->m_flOpacity = m_flOpacity;
    // Matches shipped duplicate CUtlString assignment around each sub-mask image pointer (client.dll:0xb42e47..0xb42ea7)
    pTarget->m_strUrlSub1 = m_strUrlSub1;
    pTarget->m_pImageSub1 = m_pImageSub1;
    pTarget->m_strUrlSub1 = m_strUrlSub1;
    pTarget->m_strUrlSub2 = m_strUrlSub2;
    pTarget->m_pImageSub2 = m_pImageSub2;
    pTarget->m_strUrlSub2 = m_strUrlSub2;
    pTarget->m_strUrlSub3 = m_strUrlSub3;
    pTarget->m_pImageSub3 = m_pImageSub3;
    pTarget->m_strUrlSub3 = m_strUrlSub3;
    pTarget->m_bDirty = m_bDirty;
}

// client.dll:0xb431a0 (241 B)
void CStylePropertyOpacityMask::GetValueAsString(CStyleBufferString* pOut) {
    if (!m_strUrl.m_pString) {
        pOut->AppendInline("none");
        return;
    }
    pOut->AppendUrl(m_strUrl.m_pString);
    pOut->AppendInline(" ");
    pOut->AppendString("%f", m_flOpacity);
}

// client.dll:0xb42f00 (251 B)
void CStylePropertyOpacityMask::Interpolate(void* pPanel, const CStylePropertyOpacityMask* pTarget, float flProgress) {
    (void)pPanel;
    if (!pTarget->m_strUrl.m_pString) {
        m_flOpacity = m_flOpacity - (m_flOpacity * flProgress);
    } else if (!m_strUrl.m_pString) {
        m_strUrl = pTarget->m_strUrl;
        m_flOpacity = flProgress * pTarget->m_flOpacity;
    } else {
        m_strUrl = pTarget->m_strUrl;
        m_flOpacity = (pTarget->m_flOpacity - m_flOpacity) * flProgress + m_flOpacity;
    }
    m_strUrlSub1 = pTarget->m_strUrlSub1;
    m_pImageSub1 = pTarget->m_pImageSub1;
    m_strUrlSub1 = pTarget->m_strUrlSub1;
    m_strUrlSub2 = pTarget->m_strUrlSub2;
    m_pImageSub2 = pTarget->m_pImageSub2;
    m_strUrlSub2 = pTarget->m_strUrlSub2;
    m_strUrlSub3 = pTarget->m_strUrlSub3;
    m_pImageSub3 = pTarget->m_pImageSub3;
    m_strUrlSub3 = pTarget->m_strUrlSub3;
}

// client.dll:0xb4f1a0 (192 B)
bool CStylePropertyOpacityMask::BParseSubMask(
    const char* pszValue, float* pflOpacity, IImageSourceRef** ppImg, CStyleImageString* pUrl) {
    if (V_stricmp_fast("none", pszValue) == 0) {
        *ppImg = nullptr;
        *pflOpacity = 0.0f;
        return true;
    }
    CStyleImageString url;
    if (!BParseStyleImageUrl(&url, pszValue, &pszValue)) {
        return false;
    }
    *pUrl = url;
    if (!pUrl->m_pString) {
        return false;
    }
    pszValue = SkipStyleWhitespace(pszValue);
    if (!BParseStyleFloat(pflOpacity, pszValue, &pszValue)) {
        *pflOpacity = 1.0f;
    }
    return true;
}

} // namespace panorama
