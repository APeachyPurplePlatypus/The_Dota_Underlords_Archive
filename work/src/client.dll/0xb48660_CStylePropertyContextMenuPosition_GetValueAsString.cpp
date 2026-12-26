// src: RTTI (.?AVCStylePropertyContextMenuPosition@panorama@@), str " ", "%s" (client.dll:0xb48660)
// panorama::CStylePropertyContextMenuPosition::GetValueAsString (client.dll:0xb48660, 187 B). Panorama area recipe:
// 14.29.30037 valve /fp:fast.
#include "include/w162_panorama_style_strings.h"

namespace panorama {

void CStylePropertyContextMenuPosition::GetValueAsString(CFmtStr1024* pOut) const {
    bool bFirst = true;
    for (uint8_t ePosition : m_ePosition) {
        if (bFirst)
            bFirst = false;
        else
            pOut->Append(" ");
        pOut->AppendFormat("%s", FUN_00b3d380(ePosition));
    }
}

} // namespace panorama
