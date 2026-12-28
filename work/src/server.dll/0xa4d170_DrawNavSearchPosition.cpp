#include "source2/debug_overlay_wrappers_g14.h"
#include "source2/nav_search_hex_lattice.h"

extern IVDebugOverlay* g_pDebugOverlay; // src: server.dll:0x12b6380

// src: RTTI - std::_Func_impl_no_alloc lambda with signature NavSearchPosResult_t(const Vector&).
// src: guess - named equivalent of the navigation search callback at server.dll:0xa4d170.
struct DrawNavSearchPosition {
    NavSearchPosResult_t operator()(const Vector& position) const;
};

NavSearchPosResult_t DrawNavSearchPosition::operator()(const Vector& position) const {
    constexpr float radius = 2.0f;
    const auto makeTransform = [&position]() {
        DebugOverlayMatrix3x4_t transform;
        DebugOverlaySetIdentityMatrix(transform);
        transform.m_flMatVal[0][3] = position.x;
        transform.m_flMatVal[1][3] = position.y;
        transform.m_flMatVal[2][3] = position.z;
        return transform;
    };

    IVDebugOverlay* overlay = g_pDebugOverlay;
    const ColorRGBA_t white(255, 255, 255, 255);
    overlay->AddCircleTransformOverlayColor(makeTransform(), radius, white, true, 0.0);
    return NAV_SEARCH_POS_CONTINUE;
}
