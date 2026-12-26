// src: RTTI (.?AVCStylePropertyTransitionProperties@panorama@@), str "none", ",\n", " ", " %s ",
//      " cubic-bezier( %1.3f, %1.3f, %1.3f, %1.3f ) " (client.dll:0xb3eaa0)
// panorama::CStylePropertyTransitionProperties::GetValueAsString (client.dll:0xb3eaa0, 586 B in 3 chunks).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include "include/w168_panorama_transition.h"

namespace panorama {

void CStylePropertyTransitionProperties::GetValueAsString(CFmtStr1024* pOut) const {
    if (m_vecTransitions.Count() == 0) {
        pOut->Append("none");
        return;
    }

    for (int i = 0; i < m_vecTransitions.Count(); i++) {
        if (i > 0)
            pOut->Append(",\n");

        const TransitionProperties_t& transition = m_vecTransitions[i];
        pOut->Append(FUN_00bae410(transition.m_symProperty));
        pOut->Append(" ");
        FUN_00b33330(pOut, (float)transition.m_flDuration);
        if (transition.m_eTimingFunction != 6) {
            pOut->AppendFormat(" %s ", FUN_00b3d320(transition.m_eTimingFunction));
        } else {
            pOut->AppendFormat(" cubic-bezier( %1.3f, %1.3f, %1.3f, %1.3f ) ",
                               transition.m_curve.m_vecPoints[1].x, transition.m_curve.m_vecPoints[1].y,
                               transition.m_curve.m_vecPoints[2].x, transition.m_curve.m_vecPoints[2].y);
        }
        FUN_00b33330(pOut, (float)transition.m_flDelay);
    }
}

} // namespace panorama
