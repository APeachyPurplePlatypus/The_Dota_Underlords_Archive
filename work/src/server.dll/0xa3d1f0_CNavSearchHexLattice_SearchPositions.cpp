// src: RTTI .?AVCNavSearchHexLattice@@ (vtable server.dll:0xfab278); console variable names at 0x8f890 and 0x8f8d0. Method names are guesses.
#include "source2/nav_search_hex_lattice.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/tier1/convar.h"

extern ConVar nav_search_lattice_progressive_scale; // src: server.dll:0x1297130, "1.7"
extern ConVar nav_search_lattice_initial_scale;     // src: server.dll:0x12971c0, "3.0"

// server.dll:0xa3d1f0 (541 B)
void CNavSearchHexLattice::SearchPositions() {
    Search(m_vecCenter, m_flRadius);

    const float flProgressiveScale = nav_search_lattice_progressive_scale.GetFloat();
    float flScale = m_flSpacing / nav_search_lattice_initial_scale.GetFloat();
    m_flRingInner = 0.0f;
    m_flRingOuter = flScale * 4.1f;
    while (m_flRingOuter <= m_flRadius) {
        VectorCopy(m_vecCenter, m_vecLatticeOrigin);
        m_flLatticeScale = flScale;
        bool bStopped = SearchRing();
        m_positions.RemoveAll();
        if (bStopped)
            return;

        m_flRingInner = m_flRingOuter * 1.01f;
        m_flRingOuter = m_flRingOuter * flProgressiveScale;
        if (m_flRingOuter < m_flRadius && m_flRingOuter > m_flRadius / flProgressiveScale)
            m_flRingOuter = m_flRadius;
        flScale *= flProgressiveScale;
    }

    m_areas.RemoveAll();
    m_positions.RemoveAll();
}
