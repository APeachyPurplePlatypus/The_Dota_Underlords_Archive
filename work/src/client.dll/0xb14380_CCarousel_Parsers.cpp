// src: called by the property parser of CCarousel (client.dll:0xb15500, RTTI .?AVCCarousel@panorama@@); str "LeftOfFocus%d",
//      "RightOfFocus%d", "Focused", "PreviouslyLeft", "PreviouslyRight". guess: the function names.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/tier1/fmtstr.h"
#include <float.h>
#include <stdlib.h>

namespace panorama {

const char* SkipStyleWhitespace(const char* psz);                                // src: client.dll:0xb3ddd0
bool BSkipStyleComma(const char* pchText, const char** ppchEnd);                 // src: client.dll:0xb3c810
bool BParseStyleTime(double* pflTime, const char* pchText, const char** ppchEnd); // src: client.dll:0xb3add0

typedef bool (*ParseLengthFn_t)(CUILength* pLength, const char* pchText, const char** ppchEnd, float flScale);

// client.dll:0xb14380
bool BParseLengthList(CUtlVector<CUILength>* pvecLengths, ParseLengthFn_t pfnParse, const char* pchText, float flScale) {
    while (*pchText) {
        CUILength length = {FLT_MIN, 0};
        if (!pfnParse(&length, pchText, &pchText, flScale))
            return false;
        pvecLengths->AddToTail(length);
        if (!BSkipStyleComma(pchText, &pchText)) {
            pchText = SkipStyleWhitespace(pchText);
            if (*pchText)
                return false;
        }
    }
    return true;
}

// client.dll:0xb14b40
void CCarousel::UpdateFocusClasses(CPanel2D* pChild, int nChild, int nFocused) {
    static CPanoramaSymbol s_symPreviouslyLeft("PreviouslyLeft");
    static CPanoramaSymbol s_symPreviouslyRight("PreviouslyRight");

    int nDistance = abs(nFocused - nChild);
    if (nChild < nFocused) {
        pChild->AddClass(CFmtStr("LeftOfFocus%d", nDistance).Get());
        pChild->m_pPanel->AddClass(s_symPreviouslyLeft);
        pChild->m_pPanel->RemoveClass(s_symPreviouslyRight);
    } else if (nChild > nFocused) {
        pChild->AddClass(CFmtStr("RightOfFocus%d", nDistance).Get());
        pChild->m_pPanel->AddClass(s_symPreviouslyRight);
        pChild->m_pPanel->RemoveClass(s_symPreviouslyLeft);
    } else if (nChild == nFocused) {
        pChild->m_pPanel->AddClass("Focused");
    }
}

// guess: name; the form of BParseLengthList for times, inline in client.dll:0xb1bbd0.
static bool BParseTimeList(CUtlVector<double>* pvecTimes, const char* pchText) {
    while (*pchText) {
        double flTime;
        if (!BParseStyleTime(&flTime, pchText, &pchText))
            return false;
        pvecTimes->AddToTail(flTime);
        if (!BSkipStyleComma(pchText, &pchText)) {
            pchText = SkipStyleWhitespace(pchText);
            if (*pchText)
                return false;
        }
    }
    return true;
}

// client.dll:0xb1bbd0 "<delay>" or "<delay>, <random delay>"
bool CCarousel::BParseAutoScrollDelay(const char* pchValue) {
    CUtlVector<double> vecTimes;
    if (!BParseTimeList(&vecTimes, pchValue))
        return false;
    if (vecTimes.Count() == 0 || vecTimes.Count() > 2)
        return false;

    float flDelay = (float)vecTimes[0];
    float flRandomDelay = vecTimes.Count() > 1 ? (float)vecTimes[1] : 0.0f;
    if (m_flAutoScrollDelay != flDelay || m_flAutoScrollRandomDelay != flRandomDelay) {
        m_flAutoScrollDelay = flDelay;
        m_flAutoScrollRandomDelay = flRandomDelay;
        QueueAutoScroll();
    }
    return true;
}

} // namespace panorama
