// src: RTTI .?AVCStylePropertyTransform3D@panorama@@ slots 3 and 10 (vtable client.dll:0xcc4368).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <math.h>
#include "source2/panorama/iuipanel.h"
#include "source2/panorama_style_p16.h"

bool operator==(const Vector& a, const Vector& b); // src: client.dll:0x8f040

namespace panorama {

static const float k_flSizeTolerance = 0.0001f; // guess: name

// client.dll:0xb52ad0 (454 B). The matrix of an interpolated property is kept until a new list of transforms arrives.
VMatrix CStylePropertyTransform3D::GetTransformMatrix(float flParentWidth, float flParentHeight) const {
    if (m_bMatrixDirty || (!m_bHasCachedMatrix && (fabsf(flParentWidth - m_flCachedWidth) > k_flSizeTolerance ||
                                                   fabsf(flParentHeight - m_flCachedHeight) > k_flSizeTolerance))) {
        m_flCachedWidth = flParentWidth;
        m_flCachedHeight = flParentHeight;
        m_bMatrixDirty = false;
        m_CachedMatrix = VMatrix::GetIdentityMatrix();
        for (int i = 0; i < m_vecTransforms.Count(); ++i) {
            m_CachedMatrix = m_vecTransforms[i]->GetTransformMatrix(flParentWidth, flParentHeight) * m_CachedMatrix;
        }
    }
    return m_CachedMatrix;
}

// client.dll:0xb4cbf0 (442 B)
void CStylePropertyTransform3D::Interpolate(IUIPanel* pPanel, const CStyleProperty* pTargetProperty, float flProgress) {
    if (pTargetProperty->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    const CStylePropertyTransform3D* pTarget = static_cast<const CStylePropertyTransform3D*>(pTargetProperty);

    float flParentWidth = 0.0f;
    float flParentHeight = 0.0f;
    if (IUIPanel* pParent = pPanel->GetParent()) {
        flParentWidth = pParent->GetActualRenderWidth();
        flParentHeight = pParent->GetActualRenderHeight();
    }

    VMatrix matFrom = GetTransformMatrix(flParentWidth, flParentHeight);
    VMatrix matTo = pTarget->GetTransformMatrix(flParentWidth, flParentHeight);
    m_vecTransforms.PurgeAndDeleteElements();
    m_CachedMatrix = InterpolateTransformMatrix(matFrom, matTo, flProgress);
    m_bMatrixDirty = false;
    m_bHasCachedMatrix = true;
}

// client.dll:0xb4cf90 (427 B)
void CStylePropertyTransform3D::ApplyUIScale(const Vector& vecOldScale, const Vector& vecScale) {
    Vector vecUnscaled;
    vecUnscaled.Init(1.0f, 1.0f, 1.0f);
    if (vecOldScale == vecUnscaled) {
        return;
    }
    if (!m_bHasCachedMatrix) {
        for (int i = 0; i < m_vecTransforms.Count(); ++i) {
            m_vecTransforms[i]->ApplyUIScale(vecScale);
            m_bMatrixDirty = true;
        }
        return;
    }
    if (m_CachedMatrix.IsIdentity()) {
        return;
    }
    DecomposedMatrix_t parts;
    DecomposeTransformMatrix(parts, m_CachedMatrix);
    parts.m_vecTranslation.x *= vecScale.x;
    parts.m_vecTranslation.y *= vecScale.y;
    parts.m_vecTranslation.z *= vecScale.z;
    m_CachedMatrix = ComposeTransformMatrix(parts);
}

} // namespace panorama
