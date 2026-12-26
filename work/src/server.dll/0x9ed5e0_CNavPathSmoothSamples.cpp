// src: disasm (server.dll:0x9ed5e0; sub-object constructor called at +0xa0 by server.dll:0x9ecd60 in nav path smoothing TU adjacent to 0x9ecbe0; imp:tier0.dll!Plat_IsInDebugSession)
// src: guess - CNavPathSmoothSamples and member names inferred from six 48-element CUtlVectorFixedGrowable<Vector2D/float, 48> buffers
#include "source2/tier1/kv3.h"

#include <stddef.h>

struct NavSampleVec2D {
    float x;
    float y;
};

class CNavPathSmoothSamples {
public:
    CNavPathSmoothSamples();

    CUtlVectorFixedGrowableKV3<NavSampleVec2D, 48> m_Positions; // +0x000
    CUtlVectorFixedGrowableKV3<float, 48> m_Distances;          // +0x198
    CUtlVectorFixedGrowableKV3<NavSampleVec2D, 48> m_Tangents;  // +0x270
    CUtlVectorFixedGrowableKV3<float, 48> m_Curvatures;         // +0x408
    CUtlVectorFixedGrowableKV3<float, 48> m_Weights;            // +0x4e0
    CUtlVectorFixedGrowableKV3<NavSampleVec2D, 48> m_Normals;   // +0x5b8
};

static_assert(offsetof(CNavPathSmoothSamples, m_Positions) == 0x000, "m_Positions");
static_assert(offsetof(CNavPathSmoothSamples, m_Distances) == 0x198, "m_Distances");
static_assert(offsetof(CNavPathSmoothSamples, m_Tangents) == 0x270, "m_Tangents");
static_assert(offsetof(CNavPathSmoothSamples, m_Curvatures) == 0x408, "m_Curvatures");
static_assert(offsetof(CNavPathSmoothSamples, m_Weights) == 0x4e0, "m_Weights");
static_assert(offsetof(CNavPathSmoothSamples, m_Normals) == 0x5b8, "m_Normals");
static_assert(sizeof(CNavPathSmoothSamples) == 0x750, "CNavPathSmoothSamples size");

CNavPathSmoothSamples::CNavPathSmoothSamples() {}
