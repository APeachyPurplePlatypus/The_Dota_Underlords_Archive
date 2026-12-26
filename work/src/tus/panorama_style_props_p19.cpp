// src: RTTI (.?AVCStyleProperty*@panorama@@ across 32 ODR-free Panorama style property classes in client.dll).
// Reconstructed Source 2 Panorama CSS Style Property Create/Clone/Merge/Format Translation Unit.

#include "source2/panorama_style_props_p19.h"

namespace panorama {

#define DEFINE_STYLE_CREATE_CLONE(Cls)                   \
    CStyleProperty* Cls::Create() {                      \
        return new Cls();                                \
    }                                                    \
    CStyleProperty* Cls::Clone() const {                 \
        Cls* pCopy = new Cls();                          \
        return new (pCopy) Cls(*this);                   \
    }

// Family 1: Single-float properties (8 classes)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyBrightness)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyContrast)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyHueShift)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyOpacity)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyPerspective)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyRotate2DCentered)
DEFINE_STYLE_CREATE_CLONE(CStylePropertySaturation)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyZIndex)

void CStylePropertyContrast::Merge(CStylePropertyContrast* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_flValue = m_flValue;
    }
}

// Family 2: 1-byte enum properties (6 classes)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyFlowChildren)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyTextAlign)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyTextDecoration)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyTextDecorationStyle)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyTextOverflow)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyTextTransform)

void CStylePropertyFlowChildren::Merge(CStylePropertyFlowChildren* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_eFlow = m_eFlow;
    }
}

void CStylePropertyTextAlign::GetValueAsString(CStyleBufferString* pOut) const {
    pOut->AppendInline(TextAlignToString(m_eAlign));
}

void CStylePropertyTextDecoration::GetValueAsString(CStyleBufferString* pOut) const {
    pOut->AppendInline(TextDecorationToString(m_eDecoration));
}

void CStylePropertyTextDecorationStyle::GetValueAsString(CStyleBufferString* pOut) const {
    pOut->AppendInline(TextDecorationStyleToString(m_eStyle));
}

void CStylePropertyTextTransform::GetValueAsString(CStyleBufferString* pOut) const {
    pOut->AppendInline(TextTransformToString(m_eTransform));
}

// Family 3: 2-byte enum/flag properties (5 classes)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyAlign)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyMixBlendMode)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyTextureSampleMode)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyVisible)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyWhiteSpace)

void CStylePropertyVisible::Merge(CStylePropertyVisible* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_bVisible = m_bVisible;
        pTarget->m_bSet = m_bSet;
    }
}

// Family 4: 2-CStyleLength properties (4 classes)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyContextMenuArrowPosition)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyContextMenuBodyPosition)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyTooltipArrowPosition)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyTooltipBodyPosition)

// Family 5: Mixed-field properties (9 classes)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyMinHeight)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyMinWidth)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyScale2DCentered)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyLineHeight)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyTextLetterSpacing)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyOverflow)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyBlur)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyBackgroundBlur)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyUIScale)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyWashColor)

CStyleProperty* CStylePropertyPosition::Create() {
    return g_PositionPropertyPool.Alloc();
}

CStyleProperty* CStylePropertyPosition::Clone() const {
    CStylePropertyPosition* pCopy = g_PositionPropertyPool.Alloc();
    return ::new (pCopy) CStylePropertyPosition(*this);
}

// Family 6: DimensionsBase (Margin / Padding) & PerspectiveOrigin
DEFINE_STYLE_CREATE_CLONE(CStylePropertyMargin)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyPadding)
DEFINE_STYLE_CREATE_CLONE(CStylePropertyPerspectiveOrigin)

void CStylePropertyScale2DCentered::Merge(CStylePropertyScale2DCentered* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_flScaleX = m_flScaleX;
        pTarget->m_flScaleY = m_flScaleY;
    }
}

void CStylePropertyLineHeight::Merge(CStylePropertyLineHeight* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_flLineHeight = m_flLineHeight;
        pTarget->m_bSet = m_bSet;
    }
}

void CStylePropertyTextLetterSpacing::Merge(CStylePropertyTextLetterSpacing* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_flSpacing = m_flSpacing;
        pTarget->m_bSet = m_bSet;
    }
}

void CStylePropertyOverflow::Merge(CStylePropertyOverflow* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_eHorizontal = m_eHorizontal;
        pTarget->m_eVertical = m_eVertical;
        pTarget->m_bScroll = m_bScroll;
    }
}

void CStylePropertyBackgroundBlur::Merge(CStylePropertyBackgroundBlur* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_flHorizontal = m_flHorizontal;
        pTarget->m_flVertical = m_flVertical;
        pTarget->m_flPasses = m_flPasses;
    }
}

} // namespace panorama
