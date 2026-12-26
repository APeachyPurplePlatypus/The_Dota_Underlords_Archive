// src: RTTI CNavPoly, server.dll:0xc79430 vtable, 0xbb12c0 default constructor
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/navlib_volumes.h"
#include "source2/mathlib/vector_inlines.h"
#include <float.h>

extern Vector vec3_origin; // src: server.dll:0x12557a0

CNavPoly::CNavPoly()
    : m_nVertCount(4), m_nHull(0), m_nHullFlags(0), m_bInGrid(false)
{
    m_vBoundsMin.Init(FLT_MAX, FLT_MAX, FLT_MAX);
    m_vBoundsMax.Init(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    m_aVerts[0] = vec3_origin;
    m_aVerts[1] = vec3_origin;
    m_aVerts[2] = vec3_origin;
    m_aVerts[3] = vec3_origin;
    UpdateBounds();
}
