// src: client.dll:0xaf61d0 (131 B, 3 chained chunks); CPanel2D vtable 0xcbd900 slot 25.
// Iterates vecProperties, forwards each (name, value) pair to the virtual BSetProperty (slot 26, +0xd0);
// returns the AND of all per-property results (starts true, cleared by cmove when a call returns false).
#include "source2/panorama/panel2d.h"

namespace panorama {

bool CPanel2D::BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) {
    bool bSuccess = true;
    for (int32_t i = 0; i < vecProperties.Count(); ++i) {
        const ParsedPanelProperty_t& property = vecProperties[i];
        if (!BSetProperty(property.m_Name, property.m_pchValue))
            bSuccess = false;
    }
    return bSuccess;
}

} // namespace panorama
