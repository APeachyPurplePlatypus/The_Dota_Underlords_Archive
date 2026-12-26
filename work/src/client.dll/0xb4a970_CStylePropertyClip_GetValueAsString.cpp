// src: RTTI (.?AVCStylePropertyClip@panorama@@), str "rect( ", ", ", ") ", "radial( ", " ", ")" (client.dll:0xb4a970)
// panorama::CStylePropertyClip::GetValueAsString (client.dll:0xb4a970, 911 B). Panorama area recipe: 14.29.30037 valve /fp:fast.
#include "include/w162_panorama_style_strings.h"

namespace panorama {

void CStylePropertyClip::GetValueAsString(CFmtStr1024* pOut) const {
    if (m_bRect) {
        pOut->Append("rect( ");
        FUN_00b337d0(pOut, m_RectTop);
        pOut->Append(", ");
        FUN_00b337d0(pOut, m_RectRight);
        pOut->Append(", ");
        FUN_00b337d0(pOut, m_RectBottom);
        pOut->Append(", ");
        FUN_00b337d0(pOut, m_RectLeft);
        pOut->Append(") ");
    }
    if (m_bRadial) {
        pOut->Append("radial( ");
        FUN_00b337d0(pOut, m_CenterX);
        pOut->Append(" ");
        FUN_00b337d0(pOut, m_CenterY);
        pOut->Append(", ");
        FUN_00b324e0(pOut, m_flStartAngle);
        pOut->Append(", ");
        FUN_00b324e0(pOut, m_flSweepAngle);
        pOut->Append(")");
    }
}

} // namespace panorama
