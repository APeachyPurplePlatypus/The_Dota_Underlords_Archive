// src: RTTI (.?AVCDACShadowBoundarySystem@@), str ("r_dac_shadow_focus_area_square_size"),
//      disasm client.dll:0x761490 (282 B, 3 chunks); guess: function name
#include "source2/client_dac_shadow_boundary_system.h"

// client.dll:0x761490 (282 B, 3 chunks)
void SetDACShadowBoundaryAttributes(CVector4DAttributeMap* pAttrMap, bool bDisable, int nMode) {
    if (bDisable) {
        return;
    }

    constexpr uint32_t kShadowFocusAreaMinKey = 0x4e42267cu;
    constexpr uint32_t kShadowFocusAreaMaxKey = 0x1cbd8b77u;

    if (nMode == 0 &&
        g_DACShadowBoundarySystem.m_vMins.x <= g_DACShadowBoundarySystem.m_vMaxs.x &&
        g_DACShadowBoundarySystem.m_vMins.y <= g_DACShadowBoundarySystem.m_vMaxs.y &&
        g_DACShadowBoundarySystem.m_vMins.z <= g_DACShadowBoundarySystem.m_vMaxs.z) {
        Vector vMins = g_DACShadowBoundarySystem.m_vMins;
        Vector vMaxs = g_DACShadowBoundarySystem.m_vMaxs;
        pAttrMap->Set(kShadowFocusAreaMinKey, Vector4D(vMins.x, vMins.y, vMins.z, 0.0f));
        pAttrMap->Set(kShadowFocusAreaMaxKey, Vector4D(vMaxs.x, vMaxs.y, vMaxs.z, 0.0f));
    } else {
        float flExtent = r_dac_shadow_focus_area_square_size.GetFloat();
        if (flExtent > 0.0f) {
            pAttrMap->Set(kShadowFocusAreaMinKey, Vector4D(-flExtent, -flExtent, 0.0f, 0.0f));
            pAttrMap->Set(kShadowFocusAreaMaxKey, Vector4D(flExtent, flExtent, flExtent, 0.0f));
        }
    }
}
