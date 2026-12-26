// src: RTTI (.?AVCStylePropertyBackgroundColor@panorama@@, vtable client.dll:0xcc5508 slot 1) (client.dll:0xb3ef00)
// panorama::CStylePropertyBackgroundColor::MergeInto (207 B, 3 chunks; method name as for the other style
// properties' slot 1): copies the brushes into the target and applies the (inherited) opacity to every brush.
// The brush loop is a range-for over the lean vector (begin()/end() each through Base(), own accessors in
// w168_panorama_fillbrush.h).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include "include/w168_panorama_fillcolor.h"

namespace panorama {

void CStylePropertyBackgroundColor::MergeInto(CStyleProperty* pTarget) const {
    if (pTarget->m_eSym.m_nId != m_eSym.m_nId)
        return;
    CStylePropertyBackgroundColor* pBackground = static_cast<CStylePropertyBackgroundColor*>(pTarget);
    if (m_bImportant)
        pBackground->m_bImportant = true;
    if (pBackground->BIsDefault())
        return;

    pBackground->m_Brushes = m_Brushes;
    if (pBackground->m_flOpacity == -1.0f)
        pBackground->m_flOpacity = m_flOpacity;
    if (pBackground->m_flOpacity == -1.0f)
        return;
    for (CFillBrushCollection::FillBrush_t& brush : pBackground->m_Brushes)
        brush.m_flOpacity = pBackground->m_flOpacity;
}

} // namespace panorama
