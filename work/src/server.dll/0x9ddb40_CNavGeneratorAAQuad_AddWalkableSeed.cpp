#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
// src: RTTI (.?AVCNavGeneratorAAQuad@@ in server.dll:0x9ddb40, 434 B across 5 chunks);
//      public Source SDK game/server/nav.h SnapToGrid, nav_mesh.h WalkableSeedSpot, nav_generate.cpp AddWalkableSeed;
//      GenerationStepSize @ server.dll:0x1136160 (25.0f).
#include "source2/server_navgen.h"

// public Source SDK game/server/nav.h
inline float SnapToGrid(float value) {
    int c = static_cast<int>(value + ((value < 0.0f) ? -GenerationStepSize * 0.5f : GenerationStepSize * 0.5f));
    c /= static_cast<int>(GenerationStepSize);
    return c * GenerationStepSize;
}

// server.dll:0x9ddb40 (434 B across 5 chunks: 0x9ddb40, 0x9ddc29, 0x9ddc34, 0x9ddcab, 0x9ddcbe)
void CNavGeneratorAAQuad::AddWalkableSeed(const Vector& vPos, const Vector& vNormal) {
    WalkableSeedSpot spot;
    spot.pos.x = SnapToGrid(vPos.x);
    spot.pos.y = SnapToGrid(vPos.y);
    spot.pos.z = vPos.z;
    spot.normal.x = vNormal.x;
    spot.normal.y = vNormal.y;
    spot.normal.z = vNormal.z;

    m_walkableSeeds.AddToTail(spot);
}
