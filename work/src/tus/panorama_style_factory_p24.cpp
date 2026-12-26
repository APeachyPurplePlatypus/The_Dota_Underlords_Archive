// src: RTTI (.?AVCStyleProperty@panorama@@, .?AVCStylePropertyBorderRadius@panorama@@,
//            .?AVCStylePropertyBackgroundColor@panorama@@);
//      verified against client.dll:0xb517b0, 0xb51640.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#include <new>
#include "source2/panorama_style_factory_p24.h"

namespace panorama {

// 1. CreateStylePropertyBorderRadius (client.dll:0xb517b0, 121 B)
static inline CStyleProperty* ConstructBorderRadius(void* pMem) {
    CStylePropertyBorderRadius* p = ::new (pMem) CStylePropertyBorderRadius(g_SymBorderRadius);
    p->m_Corners[0].m_Horizontal.m_flValue = FLT_MIN; p->m_Corners[0].m_Horizontal.m_eUnits = 0;
    p->m_Corners[0].m_Vertical.m_flValue = FLT_MIN;   p->m_Corners[0].m_Vertical.m_eUnits = 0;
    p->m_Corners[1].m_Horizontal.m_flValue = FLT_MIN; p->m_Corners[1].m_Horizontal.m_eUnits = 0;
    p->m_Corners[1].m_Vertical.m_flValue = FLT_MIN;   p->m_Corners[1].m_Vertical.m_eUnits = 0;
    p->m_Corners[2].m_Horizontal.m_flValue = FLT_MIN; p->m_Corners[2].m_Horizontal.m_eUnits = 0;
    p->m_Corners[2].m_Vertical.m_flValue = FLT_MIN;   p->m_Corners[2].m_Vertical.m_eUnits = 0;
    p->m_Corners[3].m_Horizontal.m_flValue = FLT_MIN; p->m_Corners[3].m_Horizontal.m_eUnits = 0;
    p->m_Corners[3].m_Vertical.m_flValue = FLT_MIN;   p->m_Corners[3].m_Vertical.m_eUnits = 0;
    return p;
}

CStyleProperty* CreateStylePropertyBorderRadius() {
    void* pMem = PanoramaStyleAlloc(sizeof(CStylePropertyBorderRadius));
    return pMem ? ConstructBorderRadius(pMem) : nullptr;
}

// 2. CreateStylePropertyBackgroundColor (client.dll:0xb51640, 71 B)
CStylePropertyFillColor::CStylePropertyFillColor(CStyleSymbol eSym) : CStyleProperty(eSym) {
    m_Brushes.m_nCount = 0;
    m_Brushes.m_nAllocated = 1;
}

CStylePropertyBackgroundColor::CStylePropertyBackgroundColor(CStyleSymbol eSym)
    : CStylePropertyFillColor(eSym), m_flOpacity(-1.0f) {
}

static inline CStyleProperty* ConstructBackgroundColor(void* pMem) {
    return ::new (pMem) CStylePropertyBackgroundColor(g_SymBackgroundColor);
}

CStyleProperty* CreateStylePropertyBackgroundColor() {
    void* pMem = PanoramaStyleAlloc(sizeof(CStylePropertyBackgroundColor));
    return pMem ? ConstructBackgroundColor(pMem) : nullptr;
}

} // namespace panorama
