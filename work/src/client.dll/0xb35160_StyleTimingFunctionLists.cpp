// src: the parsers of CStylePropertyAnimationProperties and CStylePropertyTransitionProperties (RTTI of both) call them for the
//      timing functions (client.dll:0xb45575, 0xb3e902). guess: function names, after BParseMemberList of the same classes.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#include "include/w168_panorama_transition.h"

namespace panorama {

static bool IsStyleWhitespace(char c) {
    switch (c) {
    case '\t': case '\n': case '\v': case '\f': case '\r': case ' ':
        return true;
    }
    return false;
}

static const char* SkipStyleWhitespaceInline(const char* psz) {
    while (IsStyleWhitespace(*psz)) {
        ++psz;
    }
    return psz;
}

static bool BSkipStyleCommaInline(const char* pchText, const char** ppchEnd) {
    pchText = SkipStyleWhitespaceInline(pchText);
    if (*pchText != ',')
        return false;
    *ppchEnd = pchText + 1;
    return true;
}

// client.dll:0xb35160
bool BParseTimingFunctionList(CUtlVector<uint8_t>* pvecTimingFunctions, CUtlVector<CubicBezierCurve_t>* pvecCurves,
                              StyleTimingFunctionParser_t pfnParse, const char* pchText) {
    while (*pchText) {
        uint8_t eTimingFunction;
        CubicBezierCurve_t curve;
        if (!pfnParse(&eTimingFunction, &curve, pchText, &pchText))
            return false;
        pvecTimingFunctions->AddToTail(eTimingFunction);
        pvecCurves->AddToTail(curve);
        if (!BSkipStyleCommaInline(pchText, &pchText)) {
            pchText = SkipStyleWhitespaceInline(pchText);
            if (*pchText)
                return false;
        }
    }
    return true;
}

} // namespace panorama
