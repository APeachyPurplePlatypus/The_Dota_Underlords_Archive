// src: RTTI (.?AVCStylePropertyMargin@panorama@@,
//            .?AVCStylePropertyPerspectiveOrigin@panorama@@,
//            .?AVCStylePropertyTransformOrigin@panorama@@ in client.dll);
// Reconstructed Source 2 Panorama CSS Margin, PerspectiveOrigin & TransformOrigin TU.

#include "source2/panorama_style_p19.h"

namespace panorama {

// 1. CStylePropertyMargin::GetValueAsString (client.dll:0xb470d0, 1ch, 322 B)
void CStylePropertyMargin::GetValueAsString(CStyleBufferString* pOut) const {
    pOut->AppendLength(m_Top);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Right);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Bottom);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Left);
}

// 2. CStylePropertyPerspectiveOrigin::Merge (client.dll:0xb46be0, 1ch, 82 B, exact-refs)
void CStylePropertyPerspectiveOrigin::Merge(CStylePropertyPerspectiveOrigin* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_X = m_X;
        pTarget->m_Y = m_Y;
        pTarget->m_bInvert = m_bInvert;
    }
}

// 3. CStylePropertyPerspectiveOrigin::SetDefaultValue (client.dll:0xb46c60, 1ch, 56 B, exact-refs)
void CStylePropertyPerspectiveOrigin::SetDefaultValue() {
    if (!BIsDefault()) {
        m_X.m_flValue = 50.0f;
        m_X.m_eUnits = 2u;
        m_Y.m_flValue = 50.0f;
        m_Y.m_eUnits = 2u;
        m_bInvert = false;
    }
}

// 4. CStylePropertyPerspectiveOrigin::BParseProperty (client.dll:0xb47280, 1ch, 186 B)
bool CStylePropertyPerspectiveOrigin::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    bool bOk = CStyleLength::BParseLength(&m_X, pszValue, &pszValue, 1.0f) &&
               CStyleLength::BParseLength(&m_Y, pszValue, &pszValue, 1.0f);
    pszValue = SkipStyleWhitespace(pszValue);
    if (_V_strnicmp_fast(pszValue, "invert", 6) == 0) {
        m_bInvert = true;
    } else if (static_cast<int>(strlen(pszValue)) > 0) {
        return false;
    }
    return bOk;
}

// 5. CStylePropertyPerspectiveOrigin::GetValueAsString (client.dll:0xb474a0, 1ch, 226 B)
void CStylePropertyPerspectiveOrigin::GetValueAsString(CStyleBufferString* pOut) const {
    pOut->AppendLength(m_X);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Y);
    if (m_bInvert) {
        pOut->AppendInline(" invert");
    }
}

// 6. CStylePropertyTransformOrigin::SetDefaultValue (client.dll:0xb464f0, 1ch, 56 B, exact-refs)
void CStylePropertyTransformOriginFormat::SetDefaultValue() {
    if (!BIsDefault()) {
        m_X.m_flValue = 50.0f;
        m_X.m_eUnits = 2u;
        m_Y.m_flValue = 50.0f;
        m_Y.m_eUnits = 2u;
        m_bParentRelative = false;
    }
}

// 7. CStylePropertyTransformOrigin::BParseProperty (client.dll:0xb46890, 1ch, 186 B)
bool CStylePropertyTransformOriginFormat::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    bool bOk = CStyleLength::BParseLength(&m_X, pszValue, &pszValue, 1.0f) &&
               CStyleLength::BParseLength(&m_Y, pszValue, &pszValue, 1.0f);
    pszValue = SkipStyleWhitespace(pszValue);
    if (_V_strnicmp_fast(pszValue, "parent-relative", 15) == 0) {
        m_bParentRelative = true;
    } else if (static_cast<int>(strlen(pszValue)) > 0) {
        return false;
    }
    return bOk;
}

// 8. CStylePropertyTransformOrigin::GetValueAsString (client.dll:0xb46a50, 1ch, 226 B)
void CStylePropertyTransformOriginFormat::GetValueAsString(CStyleBufferString* pOut) const {
    pOut->AppendLength(m_X);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Y);
    if (m_bParentRelative) {
        pOut->AppendInline(" parent-relative");
    }
}

} // namespace panorama
