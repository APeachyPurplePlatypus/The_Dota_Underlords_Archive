// The function object that marks a position found by a navigation mesh search
// src: RTTI std::_Func_impl_no_alloc<<lambda>, NavSearchPosResult_t, const Vector&, const CNavArea&> (vtable server.dll:0xfab158);
//      server.dll:0x9f22fc hands it to the search. The original is a lambda; guess: its name here
#include <functional>

#include "source2/navlib_volumes.h"
#include "source2/color.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // Vector, QAngle and Color come from the headers above
#include "source2/nav_func_ref.h"
#include "source2/debug_visualizer.h"
#include "source2/interfaces/idebugoverlay.h"

extern IVDebugOverlay* g_pDebugOverlay; // src: server.dll:0x12b6380
extern ColorRGBA_t g_NavSearchPosColor; // src: server.dll:0x11faf04; guess: name

struct DrawNavSearchPos {
    NavSearchPosResult_t operator()(const Vector& vecPosition, const CNavArea& area) const {
        NavColor32_t areaColor = { 0xa6, 0xff, 0x6c, 0xff };
        if (g_pNavAreaDebugDraw)
            g_pNavAreaDebugDraw->DrawArea(&area, areaColor, 0.0f, 1, &g_vNavVec3Origin, 0.0f);
        g_pDebugOverlay->AddCrossOverlayColor(vecPosition, 2.0f, g_NavSearchPosColor, true, 0.0);
        return NAV_SEARCH_POS_CONTINUE;
    }
};

// server.dll:0xa4d0c0 (136 B): _Do_call
template class std::_Func_impl_no_alloc<DrawNavSearchPos, NavSearchPosResult_t, const Vector&, const CNavArea&>;
