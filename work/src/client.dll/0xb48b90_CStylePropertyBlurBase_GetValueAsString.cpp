// src: RTTI (.?AVCStylePropertyBlurBase@panorama@@ in client.dll, vtable slot 7); str "none", "gaussian( ", ", ", ")"
// panorama::CStylePropertyBlurBase::GetValueAsString (client.dll:0xb48b90, 499 B, 3 chunks)
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w158_panorama_style_props.h"

namespace panorama {

void CStylePropertyBlurBase::GetValueAsString(CStyleBufferString* pOut) const {
    if (m_flHorizontal == 0.0f && m_flVertical == 0.0f && m_flPasses == 0.0f) {
        pOut->AppendInline("none");
        return;
    }
    pOut->AppendInline("gaussian( ");
    AppendStyleFloat(pOut, m_flHorizontal);
    pOut->AppendInline(", ");
    AppendStyleFloat(pOut, m_flVertical);
    pOut->AppendInline(", ");
    AppendStyleFloat(pOut, m_flPasses);
    pOut->AppendInline(")");
}

} // namespace panorama
