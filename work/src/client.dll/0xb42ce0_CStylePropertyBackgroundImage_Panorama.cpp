// src: RTTI (.?AVCStylePropertyBackgroundImage@panorama@@, .?AVCStyleProperty@panorama@@ in client.dll)
//      str ", " @ 0xd4b124
// Reconstructed Source 2 panorama::CStylePropertyBackgroundImage methods (2 functions / 6 RVAs in client.dll, +363 B):
//   CStylePropertyBackgroundImage::GetValueAsString (0xb426a0, 164 B, 3-chunk CHAININFO),
//   CStylePropertyBackgroundImage::ClearPendingRemovals (0xb41d00, 199 B, 3-chunk CHAININFO).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_style_bgimage.h"

namespace panorama {

// client.dll:0xb426a0 (164 B coalesced 3-chunk CHAININFO)
void CStylePropertyBackgroundImage::GetValueAsString(CStyleBufferString* pOut) {
    for (int32_t i = 0; i < m_vecLayers.m_Size; ++i) {
        if (i > 0) {
            pOut->AppendInline(", ");
        }
        m_vecLayers.m_Memory.m_pMemory[i]->GetValueAsString(pOut);
    }
}

// client.dll:0xb41d00 (199 B coalesced 3-chunk CHAININFO)
void CStylePropertyBackgroundImage::ClearPendingRemovals() {
    for (int32_t i = m_vecLayers.m_Size - 1; i >= 0; --i) {
        CBackgroundImageLayer* pLayer = m_vecLayers.m_Memory.m_pMemory[i];
        if (pLayer->m_bPendingRemoval) {
            delete pLayer;
            m_vecLayers.Remove(i);
        } else {
            pLayer->m_flOpacity = 1.0f;
        }
    }
}

} // namespace panorama
