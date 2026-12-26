// src: RTTI .?AVCStylePropertyBackgroundImage@panorama@@ slot 4.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_bgimage.h"
#include "source2/tier1/utlmemory_external.h"

namespace panorama {

// guess: name; the public SDK has CUtlVector::Swap with this body
static inline void SwapLayers(CUtlVector<CBackgroundImageLayer*>& a, CUtlVector<CBackgroundImageLayer*>& b) {
    V_swap(a.m_Memory.m_nGrowSize, b.m_Memory.m_nGrowSize);
    V_swap(a.m_Memory.m_pMemory, b.m_Memory.m_pMemory);
    V_swap(a.m_Memory.m_nAllocationCount, b.m_Memory.m_nAllocationCount);
    V_swap(a.m_Size, b.m_Size);
}

// client.dll:0xb41820 (1238 B)
void CStylePropertyBackgroundImage::MergeForTransition(const CStyleProperty* pSourceProperty) {
    if (!pSourceProperty) {
        return;
    }
    if (pSourceProperty->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    const CStylePropertyBackgroundImage* pSource = static_cast<const CStylePropertyBackgroundImage*>(pSourceProperty);

    CUtlVector<CBackgroundImageLayer*> vecLayers;
    for (int i = 0; i < pSource->m_vecLayers.Count(); ++i) {
        const CBackgroundImageLayer* pSourceLayer = pSource->m_vecLayers[i];
        bool bFound = false;
        for (int j = 0; j < m_vecLayers.Count(); ++j) {
            CBackgroundImageLayer* pLayer = m_vecLayers[j];
            if (*pLayer == *pSourceLayer) {
                UtlVectorAddToTail(vecLayers, pLayer);
                m_vecLayers.Remove(j);
                bFound = true;
                break;
            }
        }
        if (!bFound) {
            CBackgroundImageLayer* pLayer = new CBackgroundImageLayer;
            *pLayer = *pSourceLayer;
            pLayer->m_bPendingRemoval = true;
            pLayer->m_flOpacity = 0.0f;
            UtlVectorAddToTail(vecLayers, pLayer);
        }
    }
    UtlVectorAddVectorToTail(vecLayers, m_vecLayers);
    SwapLayers(m_vecLayers, vecLayers);
}

} // namespace panorama
