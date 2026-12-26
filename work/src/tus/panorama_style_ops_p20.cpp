// src: RTTI (.?AVCStyleProperty*@panorama@@ across 18 frozen Panorama style property classes in client.dll).
// Reconstructed Source 2 Panorama CSS Style Property Operations Translation Unit.

#include <float.h>

#include "source2/panorama_style_ops_p20.h"

namespace panorama {

// ---------------------------------------------------------------------------
// SetDefaultValue (12 exact-refs methods)
// ---------------------------------------------------------------------------
void CStylePropertyTextureSampleModeOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_bSet = true;
    }
}

void CStylePropertyLineHeightOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_bSet = true;
    }
}

void CStylePropertyHeightOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_Length.m_flValue = FLT_MAX;
        m_Length.m_eUnits = 3u;
    }
}

void CStylePropertyPerspectiveOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_flValue = 1000.0f;
    }
}

void CStylePropertyContrastOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_flValue = 0.0f;
    }
}

void CStylePropertyBrightnessOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_flValue = 1.0f;
    }
}

void CStylePropertyScale2DCenteredOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_flScaleX = 1.0f;
        m_flScaleY = 1.0f;
    }
}

void CStylePropertyBackgroundBlurOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_flHorizontal = 0.0f;
        m_flVertical = 0.0f;
        m_flPasses = 1.0f;
    }
}

void CStylePropertyTextLetterSpacingOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_bSet = true;
    }
}

void CStylePropertyOverflowOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_bScroll = true;
    }
}

void CStylePropertyTextTransformOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_eTransform = 0;
    }
}

void CStylePropertyTransform3DOps::SetDefaultValue() {
    if (!BIsDefault()) {
        m_bIsInterpolating = true;
    }
}

// ---------------------------------------------------------------------------
// BParseProperty / Merge / BEquals / GetValueAsString (21 methods)
// ---------------------------------------------------------------------------
bool CStylePropertyWhiteSpaceOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    const char* psz = SkipStyleWhitespace(pszValue);
    if (_V_strnicmp_fast(psz, "nowrap", 7) == 0) {
        m_eMode = 0u;
        m_bSet = true;
        return true;
    }
    if (_V_strnicmp_fast(psz, "normal", 7) == 0) {
        m_eMode = 1u;
        m_bSet = true;
        return true;
    }
    return false;
}

bool CStylePropertyWidthOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    bool bOk = BParseStyleLengthWithDefault(&m_Length, pszValue, nullptr, 1.0f);
    if (m_Length.m_eUnits == 6u) {
        bOk = false;
    }
    return bOk;
}

bool CStylePropertyHeightOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    bool bOk = BParseStyleLengthWithDefault(&m_Length, pszValue, nullptr, 1.0f);
    if (m_Length.m_eUnits == 5u) {
        bOk = false;
    }
    return bOk;
}

void CStylePropertyMinHeightOps::Merge(CStylePropertyMinHeightOps* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        pTarget->m_Length = m_Length;
        pTarget->m_bHasBound = m_bHasBound;
    }
}

bool CStylePropertyMinHeightOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    if (BParseStyleLengthWithDefault(&m_Length, pszValue, nullptr, 1.0f)) {
        m_bHasBound = true;
        return true;
    }
    return false;
}

bool CStylePropertyVisibleOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    if (V_stricmp_fast("visible", pszValue) == 0) {
        m_bSet = true;
        m_bVisible = true;
        return true;
    }
    if (V_stricmp_fast("collapse", pszValue) == 0) {
        m_bSet = true;
        m_bVisible = false;
        return true;
    }
    return false;
}

bool CStylePropertyVisibleOps::BIsVisibleOrDiffers(const CStyleProperty* pOther) const {
    if (!pOther) {
        if (!m_bVisible) {
            return true;
        }
    } else if (!BEquals(pOther)) {
        return true;
    }
    return false;
}

bool CStylePropertyTextureSampleModeOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    const char* psz = SkipStyleWhitespace(pszValue);
    if (_V_strnicmp_fast(psz, "normal", 7) == 0) {
        m_eSampleMode = 0u;
        m_bSet = true;
        return true;
    }
    if (_V_strnicmp_fast(psz, "alpha-only", 11) == 0) {
        m_eSampleMode = 1u;
        m_bSet = true;
        return true;
    }
    return false;
}

bool CStylePropertyContrastOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    return BParseStyleFloat(&m_flValue, pszValue, &pszValue);
}

void CStylePropertyScale2DCenteredOps::GetValueAsString(CStyleBufferString* pOut) const {
    AppendStyleFloat(pOut, m_flScaleX);
    pOut->AppendInline(", ");
    AppendStyleFloat(pOut, m_flScaleY);
}

bool CStylePropertyBackgroundBlurOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    return BParseStyleBlur(&m_flPasses, &m_flHorizontal, &m_flVertical, pszValue, &pszValue) != 0;
}

bool CStylePropertyContextMenuArrowPositionOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    return BParseStyleLengthPair(&m_X, &m_Y, pszValue, &pszValue, 1.0f);
}

void CStylePropertyContextMenuArrowPositionOps::GetValueAsString(CStyleBufferString* pOut) const {
    pOut->AppendLength(m_X);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_Y);
}

bool CStylePropertyExitSoundOps::BEquals(const CStylePropertyExitSoundOps* pOther) const {
    if (m_eSym.m_nId != pOther->m_eSym.m_nId) {
        return false;
    }
    if (m_vecSounds.m_Size != pOther->m_vecSounds.m_Size) {
        return false;
    }
    for (int i = 0; i < m_vecSounds.m_Size; ++i) {
        if (!BStyleStringEquals(&m_vecSounds.m_pMemory[i], &pOther->m_vecSounds.m_pMemory[i])) {
            return false;
        }
    }
    return true;
}

void CStylePropertyOverflowOps::GetValueAsString(CStyleBufferString* pOut) const {
    FormatAxisValue(pOut, &m_eHorizontal);
    pOut->AppendInline(" ");
    FormatAxisValue(pOut, &m_eVertical);
}

bool CStylePropertyTextDecorationOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId == g_SymTextDecoration.m_nId) {
        int8_t eVal = ParseTextDecorationEnum(pszValue);
        m_eDecoration = eVal;
        return eVal != -1;
    }
    return false;
}

bool CStylePropertyTextDecorationStyleOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId == g_SymTextDecorationStyle.m_nId) {
        int8_t eVal = ParseTextDecorationStyleEnum(pszValue);
        m_eStyle = eVal;
        return eVal != -1;
    }
    return false;
}

bool CStylePropertyTextTransformOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId == g_SymTextTransform.m_nId) {
        int8_t eVal = ParseTextTransformEnum(pszValue);
        m_eTransform = eVal;
        return eVal != -1;
    }
    return false;
}

void CStylePropertyForegroundColorOps::Merge(CStylePropertyForegroundColorOps* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    if (m_bImportant) {
        pTarget->m_bImportant = true;
    }
    if (!pTarget->BIsDefault()) {
        CopyFillBrushCollection(&pTarget->m_Brush, &m_Brush);
    }
}

} // namespace panorama
