// Reconstructed Source 2 Translation Unit: panorama style properties (Phase 16 Track B).
// src: client.dll:0xb3de30 (CStylePropertyTransform3D::~CStylePropertyTransform3D, 292 B, 7ch, exact-refs),
//      client.dll:0xb4c9f0 (CStylePropertyTransform3D::Merge, 454 B, 5ch),
//      client.dll:0xb46470 (CStylePropertyTransformOrigin::Merge, 82 B, 1ch, exact-refs),
//      client.dll:0xb49ea0 (CStylePropertyExitSound::Merge, 172 B, 9ch),
//      client.dll:0xb4d320 (CStyleStringVector::AddVectorToTail, 177 B, 6ch),
//      client.dll:0xb3d270 (CStylePtrVector::GrowMemory, 169 B, 5ch),
//      client.dll:0xb4c790 (CStylePropertyForegroundColor::Interpolate, 125 B, 3ch).
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`).

#include "source2/panorama_style_p16.h"

namespace panorama {

CStylePropertyTransform3D::~CStylePropertyTransform3D() {
    m_vecTransforms.PurgeAndDeleteElements();
}

void CStylePropertyTransform3D::Merge(CStylePropertyTransform3D* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId)
        return;
    if (m_bImportant)
        pTarget->m_bImportant = true;
    if (pTarget->BIsDefault())
        return;
    pTarget->m_bMatrixDirty = true;
    pTarget->m_CachedMatrix = m_CachedMatrix;
    pTarget->m_vecTransforms.EnsureCapacity(pTarget->m_vecTransforms.Count() + m_vecTransforms.Count());
    for (int i = 0; i < m_vecTransforms.Count(); ++i) {
        pTarget->m_vecTransforms.AddToTail(m_vecTransforms[i]->Clone());
    }
    pTarget->m_bIsInterpolating = m_bIsInterpolating;
}

void CStylePropertyTransformOrigin::Merge(CStylePropertyTransformOrigin* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId)
        return;
    if (m_bImportant)
        pTarget->m_bImportant = true;
    if (pTarget->BIsDefault())
        return;
    pTarget->m_X = m_X;
    pTarget->m_Y = m_Y;
    pTarget->m_bParentRelative = m_bParentRelative;
}

int CStyleStringVector::AddVectorToTail(const CStyleStringVector& src) {
    int nBase = m_Size;
    int nSrcCount = src.m_Size;
    if (nSrcCount != 0) {
        GrowVector(nSrcCount);
        for (int i = 0; i < nSrcCount; ++i) {
            CopyConstruct(&m_pMemory[nBase + i], src.m_pMemory[i]);
        }
    }
    return nBase;
}

void CStylePropertyExitSound::Merge(CStylePropertyExitSound* pTarget) const {
    if (pTarget->m_eSym.m_nId == m_eSym.m_nId) {
        if (m_bImportant)
            pTarget->m_bImportant = true;
        if (pTarget->m_vecSounds.Count() == 0) {
            pTarget->m_vecSounds.CopyFrom(m_vecSounds);
        }
    }
}

void CStylePtrVector::GrowMemory(int num) {
    m_Memory.Grow(num);
}

void CStylePropertyForegroundColor::Interpolate(const IUIPanelMetrics* pPanel, const CStylePropertyForegroundColor* pTarget, float flProgress) {
    if (pTarget->m_eSym.m_nId == m_eSym.m_nId) {
        m_Brush.InterpolateWith(pPanel->GetLayoutWidth(), pPanel->GetLayoutHeight(), pTarget->m_Brush, flProgress);
    }
}

} // namespace panorama
