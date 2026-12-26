// src: RTTI .?AVCStylePropertyBackgroundImage@panorama@@; client.dll:0xb41140 (slot 1), 0xb4dd70. guess: the name MergeInto.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_bgimage.h"

namespace panorama {

// client.dll:0xb41140 (467 B), slot 1
void CStylePropertyBackgroundImage::MergeInto(CStylePropertyBackgroundImage* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId)
        return;
    if (m_bImportant)
        pTarget->m_bImportant = true;

    pTarget->m_vecLayers.EnsureCapacity(m_vecLayers.Count());
    for (int i = pTarget->m_vecLayers.Count(); i < m_vecLayers.Count(); ++i)
        pTarget->m_vecLayers.AddToTail(new CBackgroundImageLayer);
    for (int i = 0; i < m_vecLayers.Count(); ++i)
        m_vecLayers[i]->MergeInto(pTarget->m_vecLayers[i]);
}

// client.dll:0xb4dd70 (478 B)
CStylePropertyBackgroundImage::CStylePropertyBackgroundImage(const CStylePropertyBackgroundImage& other) : CStyleProperty(other) {
    m_vecLayers.EnsureCapacity(other.m_vecLayers.Count());
    for (int i = 0; i < other.m_vecLayers.Count(); ++i)
        m_vecLayers.AddToTail(new CBackgroundImageLayer);
    for (int i = 0; i < other.m_vecLayers.Count(); ++i)
        other.m_vecLayers[i]->MergeInto(m_vecLayers[i]);
}

} // namespace panorama
