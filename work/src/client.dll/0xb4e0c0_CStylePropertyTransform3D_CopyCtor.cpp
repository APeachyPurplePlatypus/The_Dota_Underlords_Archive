// src: RTTI .?AVCStylePropertyTransform3D@panorama@@; client.dll:0xb4e0c0.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_p16.h"

namespace panorama {

// client.dll:0xb4e0c0 (492 B)
CStylePropertyTransform3D::CStylePropertyTransform3D(const CStylePropertyTransform3D& other)
    : CStyleProperty(other),
      m_flCachedWidth(other.m_flCachedWidth),
      m_flCachedHeight(other.m_flCachedHeight),
      m_bMatrixDirty(other.m_bMatrixDirty),
      m_CachedMatrix(other.m_CachedMatrix),
      m_bHasCachedMatrix(other.m_bHasCachedMatrix),
      m_bIsInterpolating(other.m_bIsInterpolating) {
    m_vecTransforms.EnsureCapacity(other.m_vecTransforms.Count());
    for (int i = 0; i < other.m_vecTransforms.Count(); ++i)
        m_vecTransforms.AddToTail(other.m_vecTransforms[i]->Clone());
}

} // namespace panorama
