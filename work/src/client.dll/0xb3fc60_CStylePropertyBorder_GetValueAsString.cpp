// src: RTTI (.?AVCStylePropertyBorder@panorama@@), str "none ", "solid ", "/ ", " " (client.dll:0xb3fc60)
// panorama::CStylePropertyBorder::GetValueAsString (client.dll:0xb3fc60, 1,437 B): the four border styles, "/ ", the
// four widths, "/ ", then the four colours ("none " when unset). Panorama area recipe: 14.29.30037 valve /fp:fast.
#include "include/w162_panorama_border.h"

namespace panorama {

void CStylePropertyBorder::GetValueAsString(CFmtStr1024* pOut) const {
    pOut->Append(m_eBorderStyle[0] == 1 ? "solid " : "none ");
    pOut->Append(m_eBorderStyle[1] == 1 ? "solid " : "none ");
    pOut->Append(m_eBorderStyle[2] == 1 ? "solid " : "none ");
    pOut->Append(m_eBorderStyle[3] == 1 ? "solid " : "none ");
    pOut->Append("/ ");

    FUN_00b337d0(pOut, m_Width[0]);
    pOut->Append(" ");
    FUN_00b337d0(pOut, m_Width[1]);
    pOut->Append(" ");
    FUN_00b337d0(pOut, m_Width[2]);
    pOut->Append(" ");
    FUN_00b337d0(pOut, m_Width[3]);
    pOut->Append(" ");
    pOut->AppendFormat("/ ");

    if (m_bHasColor[0]) {
        FUN_00b325a0(pOut, m_Color[0]);
        pOut->Append(" ");
    } else {
        pOut->Append("none ");
    }
    if (m_bHasColor[1]) {
        FUN_00b325a0(pOut, m_Color[1]);
        pOut->Append(" ");
    } else {
        pOut->Append("none ");
    }
    if (m_bHasColor[2]) {
        FUN_00b325a0(pOut, m_Color[2]);
        pOut->Append(" ");
    } else {
        pOut->Append("none ");
    }
    if (m_bHasColor[3]) {
        FUN_00b325a0(pOut, m_Color[3]);
        pOut->Append(" ");
    } else {
        pOut->Append("none ");
    }
}

} // namespace panorama
