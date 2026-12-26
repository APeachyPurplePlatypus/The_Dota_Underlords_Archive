// src: RTTI (.?AVCStylePropertyFont@panorama@@ in client.dll, vtable slot 7); str "%s %s %s ", " %s"
// panorama::CStylePropertyFont::GetValueAsString (client.dll:0xb4bfc0, 151 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w158_panorama_style_props.h"

namespace panorama {

void CStylePropertyFont::GetValueAsString(CStyleBufferString* pOut) const {
    pOut->AppendString("%s %s %s ", FUN_b3d3f0(m_eFontStyle), FUN_b3d420(m_eFontWeight), FUN_b3d3c0(m_eFontVariant));
    AppendStyleFloat(pOut, m_flFontSize);
    pOut->AppendString(" %s", m_strFontFamily.Get());
}

} // namespace panorama
