// src: RTTI (.?AVCStylePropertyAnimationProperties@panorama@@), str "none", ",\n", " %s ",
//      " cubic-bezier( %1.3f, %1.3f, %1.3f, %1.3f ) ", "infinite", "normal", "alternate", "alternate-reverse",
//      "reverse", "unset" (client.dll:0xb45620)
// panorama::CStylePropertyAnimationProperties::GetValueAsString (client.dll:0xb45620, 1,228 B in 5 chunks).
// Panorama area recipe: 14.29.30037 valve /fp:fast.
#include <float.h>

#include "include/w162_panorama_style_strings.h"

namespace panorama {

void CStylePropertyAnimationProperties::GetValueAsString(CFmtStr1024* pOut) const {
    if (m_vecAnimations.Count() == 0 || m_bNone) {
        pOut->Append("none");
        return;
    }

    for (int i = 0; i < m_vecAnimations.Count(); i++) {
        if (i > 0)
            pOut->Append(",\n");

        const AnimationProperties_t& anim = m_vecAnimations[i];
        pOut->Append(anim.m_symName.String());
        pOut->Append(" ");
        FUN_00b33330(pOut, (float)anim.m_flDuration);
        if (anim.m_eTimingFunction != 6) {
            pOut->AppendFormat(" %s ", FUN_00b3d320(anim.m_eTimingFunction));
        } else {
            pOut->AppendFormat(" cubic-bezier( %1.3f, %1.3f, %1.3f, %1.3f ) ",
                               anim.m_curve.m_vecPoints[1].x, anim.m_curve.m_vecPoints[1].y,
                               anim.m_curve.m_vecPoints[2].x, anim.m_curve.m_vecPoints[2].y);
        }
        FUN_00b33330(pOut, (float)anim.m_flDelay);
        pOut->Append(" ");
        if (anim.m_flIterationCount == FLT_MAX)
            pOut->Append("infinite");
        else
            FUN_00b32f70(pOut, anim.m_flIterationCount);
        pOut->Append(" ");

        if (anim.m_eDirection == 1)
            pOut->Append("normal");
        else if (anim.m_eDirection == 2)
            pOut->Append("alternate");
        else if (anim.m_eDirection == 4)
            pOut->Append("alternate-reverse");
        else if (anim.m_eDirection == 3)
            pOut->Append("reverse");
        else if (anim.m_eDirection == 0)
            pOut->Append("unset");
    }
}

} // namespace panorama
