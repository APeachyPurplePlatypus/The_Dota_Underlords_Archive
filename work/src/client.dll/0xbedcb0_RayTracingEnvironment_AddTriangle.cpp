// Reconstructed Source 2 Translation Unit: raytrace/raytrace.cpp (RayTracingEnvironment::AddTriangle).
// src: public/raytrace.h / raytrace/raytrace.cpp; verified against client.dll:0xbedcb0 (1,212 B, 3-chunk chain);
//      str "CUtlBlockMemory<class Vector2D,int>::ChangeSize" (client.dll:0x8cdfe0 / 0xea39d8).
// Canonical recipe: area=tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN

// Own class declaration matching public/mathlib/vector2d.h and 0x8cdfe0_CUtlBlockMemory_Vector2D_ChangeSize.cpp
// so CUtlBlockMemory<class Vector2D, int>::ChangeSize mangles identically to client.dll:0x8cdfe0 (VVector2D).
class Vector2D {
public:
    float x, y;
};

#include "source2/particles_raytrace_p18.h"

// public/mathlib/vector2d.h defines a user-provided member-wise Vector2D copy constructor
// (x = src.x; y = src.y;), matching SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN on Vector.
template <>
inline Vector2D* CopyConstruct<Vector2D>(Vector2D* pMemory, const Vector2D& src) {
    pMemory->x = src.x;
    pMemory->y = src.y;
    return pMemory;
}

int RayTracingEnvironment::AddTriangle(
    int32_t id, const Vector& v1, const Vector& v2, const Vector& v3,
    const Vector& color, uint16_t flags, void* pMaterial)
{
    CacheOptimizedTriangle_t tmptri;
    tmptri.m_Data.m_GeometryData.m_nTriangleID = id;
    tmptri.m_Data.m_GeometryData.m_VertexCoordData[0] = v1.x;
    tmptri.m_Data.m_GeometryData.m_VertexCoordData[1] = v1.y;
    tmptri.m_Data.m_GeometryData.m_VertexCoordData[2] = v1.z;
    tmptri.m_Data.m_GeometryData.m_VertexCoordData[3] = v2.x;
    tmptri.m_Data.m_GeometryData.m_VertexCoordData[4] = v2.y;
    tmptri.m_Data.m_GeometryData.m_VertexCoordData[5] = v2.z;
    tmptri.m_Data.m_GeometryData.m_VertexCoordData[6] = v3.x;
    tmptri.m_Data.m_GeometryData.m_VertexCoordData[7] = v3.y;
    tmptri.m_Data.m_GeometryData.m_VertexCoordData[8] = v3.z;
    tmptri.m_Data.m_GeometryData.m_nFlags = flags;
    int idx = OptimizedTriangleList.AddToTail(tmptri);
    if (!(Flags & RTE_FLAGS_DONT_STORE_TRIANGLE_COLORS)) {
        TriangleColors.AddToTail(color);
    }
    if (!(Flags & RTE_FLAGS_DONT_STORE_TRIANGLE_MATERIALS)) {
        TriangleMaterials.AddToTail(pMaterial);
    }
    if (Flags & RTE_FLAGS_STORE_TRIANGLE_UVS) {
        m_TriangleUVs.AddToTail(vec2_origin);
        m_TriangleUVs.AddToTail(vec2_origin);
        m_TriangleUVs.AddToTail(vec2_origin);
    }
    return idx;
}
