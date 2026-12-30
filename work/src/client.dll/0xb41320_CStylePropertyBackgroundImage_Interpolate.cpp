// src: RTTI .?AVCStylePropertyBackgroundImage@panorama@@ slot 3.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_bgimage.h"
#include "source2/tier1/utlmemory_external.h"

namespace panorama {

// src: public SDK tier1/utlvector.h CUtlVector::AddToHead (GrowVector + ShiftElementsRight + CopyConstruct)
template <class T>
static inline int UtlVectorAddToHead(CUtlVector<T>& elements, const T& value) {
    if (elements.m_Size + 1 > elements.m_Memory.NumAllocated()) {
        GrowUtlMemory(elements.m_Memory, elements.m_Size + 1 - elements.m_Memory.NumAllocated());
    }
    elements.m_Size += 1;
    elements.ShiftElementsRight(0);
    CopyConstruct(&elements.m_Memory[0], value);
    return 0;
}

// client.dll:0xb41320 (1265 B)
void CStylePropertyBackgroundImage::Interpolate(IUIPanel* pPanel, const CStyleProperty* pTargetProperty, float flProgress) {
    if (pTargetProperty->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    const CStylePropertyBackgroundImage* pTarget = static_cast<const CStylePropertyBackgroundImage*>(pTargetProperty);

    CUtlVector<CBackgroundImageLayer*> vecLayers;
    for (int i = 0; i < pTarget->m_vecLayers.Count(); ++i) {
        const CBackgroundImageLayer* pTargetLayer = pTarget->m_vecLayers[i];
        bool bFound = false;
        for (int j = 0; j < m_vecLayers.Count(); ++j) {
            CBackgroundImageLayer* pLayer = m_vecLayers[j];
            if (*pLayer == *pTargetLayer) {
                float flOpacity = pTargetLayer->GetFadeOpacity(flProgress);
                pLayer->m_bPendingRemoval = pTargetLayer->m_bPendingRemoval;
                pLayer->m_flOpacity = flOpacity;
                m_vecLayers.Remove(j);
                UtlVectorAddToTail(vecLayers, pLayer);
                bFound = true;
                break;
            }
        }
        if (!bFound) {
            CBackgroundImageLayer* pLayer = new CBackgroundImageLayer;
            *pLayer = *pTargetLayer;
            pLayer->m_flOpacity = pTargetLayer->GetFadeOpacity(flProgress);
            UtlVectorAddToTail(vecLayers, pLayer);
        }
    }
    for (int i = m_vecLayers.Count() - 1; i >= 0; --i) {
        CBackgroundImageLayer* pLayer = m_vecLayers[i];
        pLayer->m_flOpacity = pLayer->GetFadeOpacity(flProgress);
        pLayer->m_bPendingRemoval = true;
        UtlVectorAddToHead(vecLayers, pLayer);
    }
    m_vecLayers.Swap(vecLayers);
}

} // namespace panorama
