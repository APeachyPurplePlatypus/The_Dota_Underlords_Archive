// src: RTTI .?AVCNavSearchHexLattice@@ (vtable server.dll:0xfab278);
//      verified against server.dll:0xa3d6e0 (CNavSearchHexLattice::operator(), 392 B, 7 chunks).
// Reconstructed Source 2 server CNavSearchHexLattice area collection callback.

#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN

#include "source2/nav_extent.h"
#include "source2/nav_search_hex_lattice.h"

// server.dll:0xa3d6e0 (392 B, 7 chunks)
NavSearchAreaResult_t CNavSearchHexLattice::operator()(CNavArea& area, NavSearchAreaInfo_t* pInfo) {
    Extent ext;
    ext.lo = m_vecCenter;
    ext.hi = m_vecCenter;
    ext.lo -= m_flRadius;
    ext.hi += m_flRadius;
    if (area.IsOverlapping(ext)) {
        m_areas.AddToTail(&area);
    }
    return NAV_SEARCH_AREA_CONTINUE;
}
