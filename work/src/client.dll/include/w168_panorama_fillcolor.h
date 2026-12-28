#pragma once
// src: RTTI (.?AVCStylePropertyFillColor@panorama@@ vtable client.dll:0xccd890,
//      .?AVCStylePropertyBackgroundColor@panorama@@ vtable client.dll:0xcc5508); layout as asserted in the frozen
//      panorama_fillcolor_p17.h (brush vector at +0x10, background opacity at +0x30), declared here on the lean
//      vector of w168_panorama_fillbrush.h (range-for over begin()/end()). Do not include together with
//      panorama_fillcolor_p17.h.

#include "w162_panorama_border.h"
#include "w168_panorama_fillbrush.h"

namespace panorama {

class CStylePropertyFillColor : public CStyleProperty {
public:
    CFillBrushCollection::CBrushVector m_Brushes; // +0x10..+0x30
};
static_assert(offsetof(CStylePropertyFillColor, m_Brushes) == 0x10, "CStylePropertyFillColor::m_Brushes");

class CStylePropertyBackgroundColor : public CStylePropertyFillColor {
public:
    float m_flOpacity; // +0x30 (-1.0f = unset)

    bool BSetFromString(CStyleSymbol symParsedName, const char* pchString) override; // src: client.dll:0xb3efd0
    void MergeInto(CStyleProperty* pTarget) const; // vtable slot 1, src: client.dll:0xb3ef00
};
static_assert(offsetof(CStylePropertyBackgroundColor, m_flOpacity) == 0x30, "CStylePropertyBackgroundColor::m_flOpacity");

} // namespace panorama
