// src: disasm (server.dll:0x9ecbe0; spring path smoother constructor, caller 0xa36da0 populates from nav_smooth_spring_* ConVars; imp:tier0.dll!Plat_IsInDebugSession)
// src: guess - CNavPathSpringSmoother and CNavFixedArray names inferred from nav_smooth_spring_* ConVars and 4-byte aligned fixed-capacity vector headers
#include <float.h>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) int Plat_IsInDebugSession(int);
}

struct SpringVec2D {
    float x;
    float y;
};

template <typename T, int MAX_ELEMS>
struct CNavFixedArray {
    int m_nCount;
    T m_Elements[MAX_ELEMS];

    CNavFixedArray() : m_nCount(0) {
        if ((reinterpret_cast<uintptr_t>(this) & 3u) != 0) {
            if (Plat_IsInDebugSession(0)) {
                __debugbreak();
            }
        }
    }
};

class CNavPathSpringSmoother {
public:
    CNavPathSpringSmoother(float flSpeed, float flSpringConst, float flSpringTensionMax);

    float m_flSpeed;                     // +0x00
    float m_flSpringConst;               // +0x04
    float m_flSpringTensionMax;          // +0x08
    float m_flForwardDistBase;           // +0x0c
    float m_flForwardDistTimeLimit;      // +0x10
    float m_flFactorDist;                // +0x14
    float m_flFactorDeriv;               // +0x18
    float m_flFactorSpeed;               // +0x1c
    float m_flTimestepMin;               // +0x20
    float m_flTimestepMax;               // +0x24
    float m_flMaxDist;                   // +0x28
    float m_flTimestepFactorSpeed;       // +0x2c
    float m_flTimestepFactorAccel;       // +0x30
    float m_flRelaxEpsilon;              // +0x34
    bool m_bRelax;                       // +0x38
    float m_flDrawScale;                 // +0x3c
    int m_nSubsteps;                     // +0x40
    int m_nBoundaryCount;                // +0x44
    const void* m_pBoundaryData;         // +0x48
    float m_flBoundaryMargin;            // +0x50
    float m_flMaxPathLength;             // +0x54
    const void* m_pSpatialGrid;          // +0x58
    void* m_pContext;                    // +0x60

    CNavFixedArray<SpringVec2D, 200> m_Positions;     // +0x0068 (0x644)
    CNavFixedArray<SpringVec2D, 200> m_Velocities;    // +0x06ac (0x644)
    CNavFixedArray<float, 200> m_Speeds;              // +0x0cf0 (0x324)
    CNavFixedArray<float, 200> m_Times;               // +0x1014 (0x324)
    CNavFixedArray<SpringVec2D, 200> m_Targets;       // +0x1338 (0x644)
    CNavFixedArray<SpringVec2D, 200> m_Accels;        // +0x197c (0x644)
};

static_assert(offsetof(CNavPathSpringSmoother, m_Positions) == 0x68, "m_Positions");
static_assert(offsetof(CNavPathSpringSmoother, m_Velocities) == 0x6ac, "m_Velocities");
static_assert(offsetof(CNavPathSpringSmoother, m_Speeds) == 0xcf0, "m_Speeds");
static_assert(offsetof(CNavPathSpringSmoother, m_Times) == 0x1014, "m_Times");
static_assert(offsetof(CNavPathSpringSmoother, m_Targets) == 0x1338, "m_Targets");
static_assert(offsetof(CNavPathSpringSmoother, m_Accels) == 0x197c, "m_Accels");

CNavPathSpringSmoother::CNavPathSpringSmoother(float flSpeed, float flSpringConst, float flSpringTensionMax)
    : m_flSpeed(100.0f)
    , m_flSpringConst(4.0f)
    , m_flSpringTensionMax(100.0f)
    , m_flForwardDistBase(50.0f)
    , m_flForwardDistTimeLimit(1.0f)
    , m_flFactorDist(0.0f)
    , m_flFactorDeriv(0.0f)
    , m_flFactorSpeed(0.0f)
    , m_flTimestepMin(0.1f)
    , m_flTimestepMax(10.0f)
    , m_flMaxDist(-1.0f)
    , m_flTimestepFactorSpeed(100.0f)
    , m_flTimestepFactorAccel(100.0f)
    , m_flRelaxEpsilon(0.01f)
    , m_bRelax(false)
    , m_flDrawScale(0.0f)
    , m_nSubsteps(2)
    , m_nBoundaryCount(0)
    , m_pBoundaryData(nullptr)
    , m_flBoundaryMargin(-1.0f)
    , m_flMaxPathLength(FLT_MAX)
    , m_pSpatialGrid(nullptr)
    , m_pContext(nullptr)
{
    if (flSpeed >= 0.0f) {
        m_flSpeed = flSpeed;
    }
    if (flSpringConst >= 0.0f) {
        m_flSpringConst = flSpringConst;
    }
    if (flSpringTensionMax >= 0.0f) {
        m_flSpringTensionMax = flSpringTensionMax;
    }
}
