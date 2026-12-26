// src: mac552 __PRETTY_FUNCTION__ "const CUtlVector<panorama::CGradientColorStop> &panorama::CFillBrush::AccessStopColors() const";
//      str "panorama::CFillBrush::AccessStopColors", "%s called on fill brush type %d\n",
//      "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\panorama\\layout\\fillbrush.h" (line 886).
// client.dll:0xbaf490 (256 B, chained). Area panorama.
#include "../../include/source2/panorama_fillcolor_p17.h"

#define FILLBRUSH_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\panorama\\layout\\fillbrush.h"

namespace panorama {

// The stop colours of a gradient brush; any other brush type is a fatal error.
const CUtlVector<CGradientColorStop>& CFillBrush::AccessStopColors() const
{
    if (m_eType != k_EFillTypeLinearGradient && m_eType != k_EFillTypeRadialGradient) {
        UTL_ERROR(FILLBRUSH_FILE, 886, __FUNCTION__, "%s called on fill brush type %d\n", __FUNCTION__, m_eType);
    }
    if (m_eType == k_EFillTypeLinearGradient)
        return m_pLinearGradient->m_vecStopColors;
    if (m_eType == k_EFillTypeRadialGradient)
        return m_pRadialGradient->m_vecStopColors;
    return m_pLinearGradient->m_vecStopColors;
}

} // namespace panorama
