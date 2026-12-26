// src: RTTI (.?AVCStylePropertyBoxShadow@panorama@@, .?AVCStylePropertyTextShadow@panorama@@,
//            .?AVCStylePropertyFont@panorama@@ in client.dll).
// Reconstructed Source 2 Panorama CSS Style Property Factory, Clone, Merge & Transition Vector TU.

#include "source2/panorama_style_props2_p20.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 1. CStylePropertyBoxShadow
// ---------------------------------------------------------------------------
void CStylePropertyBoxShadow::Merge(CStylePropertyBoxShadow* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_bSet = m_bSet;
        pTarget->m_bFill = m_bFill;
        pTarget->m_HorizOffset = m_HorizOffset;
        pTarget->m_VertOffset = m_VertOffset;
        pTarget->m_SpreadDistance = m_SpreadDistance;
        pTarget->m_BlurRadius = m_BlurRadius;
        pTarget->m_Color = m_Color;
        pTarget->m_bInset = m_bInset;
    }
}

// ---------------------------------------------------------------------------
// 2. CStylePropertyTextShadow
// ---------------------------------------------------------------------------
CStyleProperty* CStylePropertyTextShadow::Create() {
    return new CStylePropertyTextShadow();
}

void CStylePropertyTextShadow::Merge(CStylePropertyTextShadow* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_HorizOffset = m_HorizOffset;
        pTarget->m_VertOffset = m_VertOffset;
        pTarget->m_BlurRadius = m_BlurRadius;
        pTarget->m_Color = m_Color;
        pTarget->m_flStrength = m_flStrength;
        pTarget->m_bSet = m_bSet;
    }
}

// ---------------------------------------------------------------------------
// 3. CStylePropertyFont
// ---------------------------------------------------------------------------
CStyleProperty* CStylePropertyFont::Create() {
    return new CStylePropertyFont();
}

// ---------------------------------------------------------------------------
// 4. CStyleTransitionVector::EnsureTransitionCapacity
// ---------------------------------------------------------------------------
void CStyleTransitionVector::EnsureTransitionCapacity(int nNum) {
    m_Memory.EnsureCapacityExact(nNum);
}

// ---------------------------------------------------------------------------
// 5. Real-class Create / Clone factories for frozen CStyleProperty* classes
// ---------------------------------------------------------------------------
CStyleProperty* CreateStylePropertyHeight() {
    CStylePropertyHeight* p = static_cast<CStylePropertyHeight*>(::operator new(sizeof(CStylePropertyHeight)));
    if (p) {
        ::new (p) CStylePropertyHeight(g_SymHeight);
        p->m_Length.m_flValue = k_flStylePropertyUnset;
        p->m_Length.m_eUnits = 0u;
        return p;
    }
    return nullptr;
}

CStyleProperty* CloneStylePropertyHeight(const CStylePropertyHeight* pSrc) {
    CStylePropertyHeight* p = new CStylePropertyHeight(g_SymHeight);
    if (p) {
        p->m_Length.m_flValue = k_flStylePropertyUnset;
        p->m_Length.m_eUnits = 0u;
    }
    return ::new (p) CStylePropertyHeight(*pSrc);
}

CStyleProperty* CreateStylePropertyWidth() {
    CStylePropertyWidth* p = static_cast<CStylePropertyWidth*>(g_WidthPropertyPool.AllocRaw());
    if (p) {
        ::new (p) CStylePropertyWidth(g_SymWidth);
        p->m_Length.m_flValue = k_flStylePropertyUnset;
        p->m_Length.m_eUnits = 0u;
    }
    return p;
}

CStyleProperty* CloneStylePropertyWidth(const CStylePropertyWidth* pSrc) {
    CStylePropertyWidth* p = static_cast<CStylePropertyWidth*>(g_WidthPropertyPool.AllocRaw());
    if (p) {
        ::new (p) CStylePropertyWidth(g_SymWidth);
        p->m_Length.m_flValue = k_flStylePropertyUnset;
        p->m_Length.m_eUnits = 0u;
    }
    return ::new (p) CStylePropertyWidth(*pSrc);
}

CStyleProperty* CreateStylePropertyTransformOrigin() {
    CStylePropertyTransformOrigin* p = static_cast<CStylePropertyTransformOrigin*>(::operator new(sizeof(CStylePropertyTransformOrigin)));
    if (p) {
        ::new (p) CStylePropertyTransformOrigin(g_SymTransformOrigin);
        p->m_X.m_flValue = k_flStylePropertyUnset;
        p->m_X.m_eUnits = 0u;
        p->m_Y.m_flValue = k_flStylePropertyUnset;
        p->m_Y.m_eUnits = 0u;
        p->m_bParentRelative = false;
        return p;
    }
    return nullptr;
}

CStyleProperty* CloneStylePropertyTransformOrigin(const CStylePropertyTransformOrigin* pSrc) {
    CStylePropertyTransformOrigin* p = new CStylePropertyTransformOrigin(g_SymTransformOrigin);
    if (p) {
        p->m_X.m_flValue = k_flStylePropertyUnset;
        p->m_X.m_eUnits = 0u;
        p->m_Y.m_flValue = k_flStylePropertyUnset;
        p->m_Y.m_eUnits = 0u;
        p->m_bParentRelative = false;
    }
    return ::new (p) CStylePropertyTransformOrigin(*pSrc);
}

CStyleProperty* CloneStylePropertyTransform3D(const CStylePropertyTransform3D* pSrc) {
    CStyleProperty* p = CreateStylePropertyTransform3D();
    return CopyConstructTransform3D(p, pSrc);
}

} // namespace panorama
