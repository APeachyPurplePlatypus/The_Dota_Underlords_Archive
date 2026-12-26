// src: RTTI (.?AVCStylePropertyUIScale@panorama@@ in client.dll, vtable slot 7); str " "
// panorama::CStylePropertyUIScale::GetValueAsString (client.dll:0xb4b0b0, 267 B): "x y z" in percent
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w158_panorama_style_props.h"

namespace panorama {

void CStylePropertyUIScale::GetValueAsString(CStyleBufferString* pOut) const {
    FUN_b33270(pOut, m_vecScale.x * 100.0f);
    pOut->AppendInline(" ");
    FUN_b33270(pOut, m_vecScale.y * 100.0f);
    pOut->AppendInline(" ");
    FUN_b33270(pOut, m_vecScale.z * 100.0f);
}

} // namespace panorama
