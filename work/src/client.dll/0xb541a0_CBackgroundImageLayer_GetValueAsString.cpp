// src: RTTI (.?AVCStylePropertyBackgroundImage@panorama@@), str "unset", "none", " ", " / ", "contain", " %s %s"
// panorama::CBackgroundImageLayer::GetValueAsString (client.dll:0xb541a0, 655 B): one layer of the background-image
// shorthand. Panorama area recipe: 14.29.30037 valve /fp:fast.
#include "include/w162_panorama_style_strings.h"

namespace panorama {

void CBackgroundImageLayer::GetValueAsString(CFmtStr1024* pOut) const {
    if (m_nLoadState == 0) {
        pOut->Append("unset");
    } else {
        if (m_nLoadState == 1) {
            pOut->Append("none");
        } else {
            FUN_00b339e0(pOut, m_pszUrl ? m_pszUrl : "");
        }
        pOut->Append(" ");
        FUN_00b54430(&m_Position, pOut);
        pOut->Append(" / ");
        if (m_bSizeCoverOrContain == 1) {
            pOut->Append("contain");
        } else {
            FUN_00b337d0(pOut, m_Width);
            pOut->Append(" ");
            FUN_00b337d0(pOut, m_Height);
        }
        pOut->AppendFormat(" %s %s", FUN_00b3d350(m_Repeat.m_eX), FUN_00b3d350(m_Repeat.m_eY));
    }
}

} // namespace panorama
