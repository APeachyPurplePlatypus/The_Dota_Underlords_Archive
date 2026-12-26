// src: disasm (server.dll:0x9ecd60; nav path smoother constructor calling CNavPathSmoothSamples::CNavPathSmoothSamples at 0x9ed5e0; imp:tier0.dll!Plat_IsInDebugSession)
// src: guess - CNavPathSmoother and member names inferred from 0x9ecd60/0x9ed5e0 layout adjacent to 0x9ecbe0 CNavPathSpringSmoother
#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

#include <stddef.h>

extern Vector2D vec2_origin; // src: server.dll:0x1134ba0 (.data)

struct NavPathSmoothConfig_t {
    float m_flRadius;
    float m_flStepSize;
    float m_flCornerDist;
    float m_flMaxTurnRate;
    float m_flLookAhead;
    float m_flSpeed;
    float m_flTolerance;
    int m_nMaxIterations;
    int m_nFlags;
    const void* m_pFilter;

    NavPathSmoothConfig_t(const NavPathSmoothConfig_t& other)
        : m_flRadius(other.m_flRadius)
        , m_flStepSize(other.m_flStepSize)
        , m_flCornerDist(other.m_flCornerDist)
        , m_flMaxTurnRate(other.m_flMaxTurnRate)
        , m_flLookAhead(other.m_flLookAhead)
        , m_flSpeed(other.m_flSpeed)
        , m_flTolerance(other.m_flTolerance)
        , m_nMaxIterations(other.m_nMaxIterations)
        , m_nFlags(other.m_nFlags)
        , m_pFilter(other.m_pFilter)
    {}
};

static_assert(sizeof(NavPathSmoothConfig_t) == 0x30, "NavPathSmoothConfig_t size");

class CNavPathSmoothSamples {
public:
    CNavPathSmoothSamples(); // src: server.dll:0x9ed5e0

    CUtlVectorFixedGrowable<Vector2D, 48> m_Positions; // +0x000
    CUtlVectorFixedGrowable<float, 48> m_Distances;    // +0x198
    CUtlVectorFixedGrowable<Vector2D, 48> m_Tangents;  // +0x270
    CUtlVectorFixedGrowable<float, 48> m_Curvatures;   // +0x408
    CUtlVectorFixedGrowable<float, 48> m_Weights;      // +0x4e0
    CUtlVectorFixedGrowable<Vector2D, 48> m_Normals;   // +0x5b8
};

static_assert(sizeof(CNavPathSmoothSamples) == 0x750, "CNavPathSmoothSamples size");

struct NavSmoothParamRange_t {
    float m_flStart;
    float m_flEnd;
    NavSmoothParamRange_t(float s, float e) : m_flStart(s), m_flEnd(e) {}
};

class CNavPathSmoother {
public:
    CNavPathSmoother(const void* pNavSystem, const void* pPathQuery, const NavPathSmoothConfig_t& config);

    const void* m_pNavSystem;                         // +0x000
    const void* m_pPathQuery;                         // +0x008
    NavPathSmoothConfig_t m_Config;                   // +0x010
    CUtlVector<Vector2D> m_InputPoints;               // +0x040
    CUtlVector<Vector2D> m_OutputPoints;              // +0x058
    Vector2D m_vStartPos;                             // +0x070
    int m_nStartSegment;                              // +0x078
    CUtlVector<int> m_SegmentIndices;                 // +0x080
    NavSmoothParamRange_t m_ParamRange;               // +0x098
    CNavPathSmoothSamples m_Samples;                  // +0x0a0
    CUtlVectorFixedGrowable<Vector2D, 48> m_LeftPts;  // +0x7f0
    CUtlVectorFixedGrowable<Vector2D, 48> m_RightPts; // +0x988
    CUtlVectorFixedGrowable<float, 48> m_LeftDists;   // +0xb20
    CUtlVectorFixedGrowable<float, 48> m_RightDists;  // +0xbf8
    Vector2D m_vLastPoint;                            // +0xcd0
    void* m_pDebugDrawer;                             // +0xcd8
    CUtlVectorFixedGrowable<Vector, 16> m_Corners;    // +0xce0
    void* m_pContext;                                 // +0xdb8
};

static_assert(offsetof(CNavPathSmoother, m_Samples) == 0x0a0, "m_Samples");
static_assert(offsetof(CNavPathSmoother, m_LeftPts) == 0x7f0, "m_LeftPts");
static_assert(offsetof(CNavPathSmoother, m_RightPts) == 0x988, "m_RightPts");
static_assert(offsetof(CNavPathSmoother, m_LeftDists) == 0xb20, "m_LeftDists");
static_assert(offsetof(CNavPathSmoother, m_RightDists) == 0xbf8, "m_RightDists");
static_assert(offsetof(CNavPathSmoother, m_pDebugDrawer) == 0xcd8, "m_pDebugDrawer");
static_assert(offsetof(CNavPathSmoother, m_Corners) == 0xce0, "m_Corners");
static_assert(offsetof(CNavPathSmoother, m_pContext) == 0xdb8, "m_pContext");

CNavPathSmoother::CNavPathSmoother(const void* pNavSystem, const void* pPathQuery, const NavPathSmoothConfig_t& config)
    : m_pNavSystem(pNavSystem)
    , m_pPathQuery(pPathQuery)
    , m_Config(config)
    , m_vStartPos(vec2_origin)
    , m_nStartSegment(-1)
    , m_ParamRange(-1.0f, -1.0f)
    , m_pDebugDrawer(nullptr)
    , m_pContext(nullptr)
{}
