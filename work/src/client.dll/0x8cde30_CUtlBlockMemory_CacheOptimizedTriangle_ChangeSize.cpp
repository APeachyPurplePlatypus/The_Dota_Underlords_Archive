// src: str "CUtlBlockMemory<struct CacheOptimizedTriangle_t,int>::ChangeSize" (client.dll 0x8cde30, 417 B, 3-chunk chain),
//      str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlblockmemory.h", line 0x119.
// Area recipe: game (14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast).
#include "include/utlblockmemory.h"

// Own declaration of the ray tracer's packed triangle (src: public/raytrace.h, Source SDK;
// the shipped name string spells it "struct CacheOptimizedTriangle_t"). 48 bytes: the block
// allocation is nBlockSize * 0x30 (`lea r14,[rax+rax*2]; shl r14,4` in the shipped loop).
struct TriIntersectData_t {
    float m_flNx, m_flNy, m_flNz;      // plane equation
    float m_flD;
    int32_t m_nTriangleID;             // id of the triangle
    float m_ProjectedEdgeEquations[6]; // A,B,C for each edge equation
    uint8_t m_nCoordSelect0, m_nCoordSelect1; // 2d projection axes for edge testing
    uint8_t m_nFlags;                  // triangle flags
    uint8_t m_unused0;                 // no longer used
};

struct TriGeometryData_t {
    int32_t m_nTriangleID;             // id of the triangle
    float m_VertexCoordData[9];        // can't use a vector in a union
    uint8_t m_nFlags;                  // triangle flags
    signed char m_nTmpData0;           // used by kd-tree builder
    signed char m_nTmpData1;           // used by kd-tree builder
};

struct CacheOptimizedTriangle_t {
    union {
        TriIntersectData_t m_IntersectData;
        TriGeometryData_t m_GeometryData;
    } m_Data;
};
static_assert(sizeof(CacheOptimizedTriangle_t) == 0x30, "raytrace.h layout");

template void CUtlBlockMemory<CacheOptimizedTriangle_t, int>::ChangeSize(int);
