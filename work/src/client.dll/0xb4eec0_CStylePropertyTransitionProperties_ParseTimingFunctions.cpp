// src: RTTI CStylePropertyTransitionProperties@panorama, slot 6 dispatch at client.dll:0xb3e902.
// src: guess - apply transition timing functions and extend the last one to remaining entries.
#include "include/w168_panorama_transition.h"

namespace panorama {

bool BParseTimingFunctionList(CUtlVector<uint8_t>* pvecTimingFunctions, CUtlVector<CubicBezierCurve_t>* pvecCurves,
                              StyleTimingFunctionParser_t pfnParse, const char* pchText); // src: client.dll:0xb35160

bool CStylePropertyTransitionProperties::BParseTimingFunctions(StyleTimingFunctionParser_t pfnParse, const char* pchText) {
    CUtlVector<uint8_t> timingFunctions;
    CUtlVector<CubicBezierCurve_t> curves;
    if (!BParseTimingFunctionList(&timingFunctions, &curves, pfnParse, pchText) || !timingFunctions.Count())
        return false;

    for (int i = 0; i < timingFunctions.Count(); ++i) {
        if (m_vecTransitions.Count() <= i)
            AddEntry();
        m_vecTransitions[i].m_eTimingFunction = timingFunctions[i];
        m_vecTransitions[i].m_curve = curves[i];
    }

    for (int i = timingFunctions.Count(); i < m_vecTransitions.Count(); ++i) {
        m_vecTransitions[i].m_eTimingFunction = m_vecTransitions[i - 1].m_eTimingFunction;
        m_vecTransitions[i].m_curve = m_vecTransitions[i - 1].m_curve;
    }
    return true;
}

} // namespace panorama
