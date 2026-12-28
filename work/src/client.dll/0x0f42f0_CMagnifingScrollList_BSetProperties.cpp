// src: RTTI .?AVCMagnifingScrollList@panorama@@ (vtable slot 25); str "spacersize"
#include <float.h>

#include "source2/client_magnifing_scroll_list.h"

namespace panorama {

// client.dll:0xf42f0 (329 B)
bool CMagnifingScrollList::BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) {
    static CPanoramaSymbol symSpacerSize("spacersize");

    bool bSuccess = true;
    CStyleLength spacerSize(FLT_MIN, 0);
    for (const ParsedPanelProperty_t& property : vecProperties) {
        if (property.m_Name == symSpacerSize && !CStyleLength::BParseLength(&spacerSize, property.m_pchValue, nullptr, 1.0f))
            bSuccess = false;
    }

    if (spacerSize.m_eUnits != 0 && (spacerSize.m_flValue != m_SpacerSize.m_flValue || m_SpacerSize.m_eUnits != spacerSize.m_eUnits)) {
        m_SpacerSize = spacerSize;
        m_pPanel->InvalidateSizeAndPosition();
    }

    if (!CPanel2D::BSetProperties(vecProperties))
        bSuccess = false;
    return bSuccess;
}

} // namespace panorama
