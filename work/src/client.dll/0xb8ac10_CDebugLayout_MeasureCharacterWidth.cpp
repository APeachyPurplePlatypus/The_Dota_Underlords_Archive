// src: class from RTTI (.?AVCDebugLayout@panorama@@); method names are guesses.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>
#include "include/panorama_debug_layout.h"
#include "include/panorama_style_text_layout.h"

namespace panorama {

// client.dll:0xb8ac10
float MeasureCharacterWidth(CPanel2D* pPanel) {
    const char* pchFont = nullptr;
    float flSize;
    EFontStyle eStyle;
    EFontWeight eWeight;
    EFontStretch eStretch;
    pPanel->m_pPanel->AccessIUIStyle()->GetFont(&pchFont, &flSize, &eStyle, &eWeight, &eStretch);
    ETextAlign eAlign;
    pPanel->m_pPanel->AccessIUIStyle()->GetTextAlign(&eAlign);
    int nLetterSpacing;
    pPanel->m_pPanel->AccessIUIStyle()->GetLetterSpacing(&nLetterSpacing);
    float flLineHeight;
    pPanel->m_pPanel->AccessIUIStyle()->GetLineHeight(&flLineHeight);

    IUITextLayout* pLayout = UIEngine()->CreateTextLayout("W", pchFont, flSize, flLineHeight, eWeight, eStyle, eStretch, eAlign, false, false,
                                                          nLetterSpacing, 1000.0f, 1000.0f);
    if (!pLayout)
        return 0.0f;
    float flWidth;
    float flHeight;
    pLayout->GetSize(&flWidth, &flHeight);
    flWidth = ceilf(flWidth);
    UIEngine()->FreeTextLayout(pLayout);
    return flWidth;
}

} // namespace panorama
