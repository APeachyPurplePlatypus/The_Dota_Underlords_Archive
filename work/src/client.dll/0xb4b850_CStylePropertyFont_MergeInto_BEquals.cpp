// src: RTTI (.?AVCStylePropertyFont@panorama@@, .?AVCStyleProperty@panorama@@ in client.dll), vtable slots 1 and 15
// panorama::CStylePropertyFont::MergeInto (client.dll:0xb4b850, 132 B) and ::BEquals (client.dll:0xb4c100, 106 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w158_panorama_style_props.h"

namespace panorama {

void CStylePropertyFont::MergeInto(CStyleProperty* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId)
        return;
    CStylePropertyFont* pFont = static_cast<CStylePropertyFont*>(pTarget);
    if (m_bImportant)
        pFont->m_bImportant = true;
    if (pFont->m_strFontFamily.IsEmpty())
        pFont->m_strFontFamily = m_strFontFamily;
    if (pFont->m_flFontSize == STYLE_FLOAT_UNSET)
        pFont->m_flFontSize = m_flFontSize;
    if (pFont->m_eFontStyle == -1)
        pFont->m_eFontStyle = m_eFontStyle;
    if (pFont->m_eFontWeight == -1)
        pFont->m_eFontWeight = m_eFontWeight;
    if (pFont->m_eFontVariant == -1)
        pFont->m_eFontVariant = m_eFontVariant;
}

bool CStylePropertyFont::BEquals(const CStyleProperty* pOther) const {
    if (m_eSym.m_nId != pOther->m_eSym.m_nId)
        return false;
    const CStylePropertyFont* pFont = static_cast<const CStylePropertyFont*>(pOther);
    return m_strFontFamily == pFont->m_strFontFamily && m_flFontSize == pFont->m_flFontSize &&
           m_eFontStyle == pFont->m_eFontStyle && m_eFontWeight == pFont->m_eFontWeight &&
           m_eFontVariant == pFont->m_eFontVariant;
}

} // namespace panorama
