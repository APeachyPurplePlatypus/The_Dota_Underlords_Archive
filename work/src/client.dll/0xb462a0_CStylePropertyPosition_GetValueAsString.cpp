// src: RTTI (.?AVCStylePropertyPosition@panorama@@), str " " (client.dll:0xb462a0)
// panorama::CStylePropertyPosition::GetValueAsString (client.dll:0xb462a0, 234 B). Panorama area recipe:
// 14.29.30037 valve /fp:fast.
#include "include/w162_panorama_style_strings.h"

namespace panorama {

void CStylePropertyPosition::GetValueAsString(CFmtStr1024* pOut) const {
    FUN_00b337d0(pOut, m_X);
    pOut->Append(" ");
    FUN_00b337d0(pOut, m_Y);
    pOut->Append(" ");
    FUN_00b337d0(pOut, m_Z);
}

} // namespace panorama
