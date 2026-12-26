// src: str "panorama::CFillBrush::operator ==" (callee client.dll:0xbaef30); FUN_00baf3c0, tail-called from the
//      fill-colour style property compare client.dll:0xb4c8e0
// panorama: equality of two fill-brush vectors (same count, then brush and opacity of every entry).
// Recipe: panorama area, 14.29 --profile valve -- /Ob3 /fp:fast.
#include "include/w168_panorama_fillcolor.h"

namespace panorama {

bool operator==(const CFillBrush& lhs, const CFillBrush& rhs); // src: client.dll:0xbaef30 (str "panorama::CFillBrush::operator ==")

inline bool operator==(const CFillBrushCollection::FillBrush_t& lhs, const CFillBrushCollection::FillBrush_t& rhs) {
    return lhs.m_Brush == rhs.m_Brush && lhs.m_flOpacity == rhs.m_flOpacity;
}

// client.dll:0xbaf3c0
bool operator==(const CFillBrushCollection::CBrushVector& lhs, const CFillBrushCollection::CBrushVector& rhs) {
    if (lhs.m_nCount != rhs.m_nCount)
        return false;
    for (int i = 0; i < lhs.Count(); ++i) {
        if (!(lhs[i] == rhs[i]))
            return false;
    }
    return true;
}

} // namespace panorama
