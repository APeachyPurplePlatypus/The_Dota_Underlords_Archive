// src: guess - GJK simplex witness point interpolation
//      (server.dll:0xb91e20 / client.dll:0xae0ea0, 799 B x2 = 1,598 B, 6 CHAININFO chunks).
// Canonical recipe: area=mathlib (14.29.30148, --profile valve, /fp:fast /Iwork/include).

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_vector_inlines.h"

struct GjkSimplexVertex_t {
    int32_t m_nIndexA; // +0x00 guess: name (vertex index / support id A)
    int32_t m_nIndexB; // +0x04 guess: name (vertex index / support id B)
    Vector m_vPointA;  // +0x08 guess: name
    Vector m_vPointB;  // +0x14 guess: name
    Vector m_vPointW;  // +0x20 guess: name
};
static_assert(sizeof(GjkSimplexVertex_t) == 0x2c, "GjkSimplexVertex_t size");

struct GjkSimplex_t {
    int32_t m_nCount;                 // +0x00 guess: name
    GjkSimplexVertex_t m_Vertices[4]; // +0x04 guess: name
    float m_flWeights[4];             // +0xb4 guess: name

    void GetWitnessPoints(Vector* pOutA, Vector* pOutB) const; // guess: name
};
static_assert(offsetof(GjkSimplex_t, m_flWeights) == 0xb4, "GjkSimplex_t::m_flWeights offset");

void GjkSimplex_t::GetWitnessPoints(Vector* pOutA, Vector* pOutB) const {
    switch (m_nCount) {
        case 1:
            *pOutA = m_flWeights[0] * m_Vertices[0].m_vPointA;
            *pOutB = m_flWeights[0] * m_Vertices[0].m_vPointB;
            break;
        case 2:
            *pOutA = m_flWeights[0] * m_Vertices[0].m_vPointA
                   + m_flWeights[1] * m_Vertices[1].m_vPointA;
            *pOutB = m_flWeights[0] * m_Vertices[0].m_vPointB
                   + m_flWeights[1] * m_Vertices[1].m_vPointB;
            break;
        case 3:
            *pOutA = m_flWeights[0] * m_Vertices[0].m_vPointA
                   + m_flWeights[1] * m_Vertices[1].m_vPointA
                   + m_flWeights[2] * m_Vertices[2].m_vPointA;
            *pOutB = m_flWeights[0] * m_Vertices[0].m_vPointB
                   + m_flWeights[1] * m_Vertices[1].m_vPointB
                   + m_flWeights[2] * m_Vertices[2].m_vPointB;
            break;
        case 4:
            *pOutA = *pOutB = m_flWeights[0] * m_Vertices[0].m_vPointA
                            + m_flWeights[1] * m_Vertices[1].m_vPointA
                            + m_flWeights[2] * m_Vertices[2].m_vPointA
                            + m_flWeights[3] * m_Vertices[3].m_vPointA;
            break;
    }
}
