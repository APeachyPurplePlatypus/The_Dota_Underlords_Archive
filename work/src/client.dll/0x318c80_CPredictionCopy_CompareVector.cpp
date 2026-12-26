// src: called by client.dll:0x31eff7 and 0x32015a; public Source SDK CPredictionCopy::CompareVector
#include "source2/predictioncopy.h"
#include "source2/mathlib/vector_inlines.h"
#include <math.h>

bool operator==(const Vector& a, const Vector& b); // src: client.dll:0x8f040

static inline bool CompareVectorTolerance(const Vector& outValue, const Vector& inValue, float flTolerance, CPredictionCopy::difftype_t& result) {
    Vector delta = outValue - inValue;
    if (fabsf(delta.x) > flTolerance || fabsf(delta.y) > flTolerance || fabsf(delta.z) > flTolerance)
        return false;
    if (result == CPredictionCopy::IDENTICAL && delta.x == 0.0f && delta.y == 0.0f && delta.z == 0.0f)
        return true;
    result = CPredictionCopy::WITHINTOLERANCE;
    return true;
}

// client.dll:0x318c80 (291 B)
CPredictionCopy::difftype_t CPredictionCopy::CompareVector(
    const PredictionFieldDesc_t* pField,
    const CNetworkOriginCellCoordQuantizedVector* pOut,
    const CNetworkOriginCellCoordQuantizedVector* pIn,
    int nCount) {
    difftype_t result = IDENTICAL;
    float flTolerance = pField->m_pField->m_flFieldTolerance;
    if (flTolerance > 0.0f) {
        for (int i = 0; i < nCount; ++i) {
            if (!CompareVectorTolerance(pOut[i].m_vecValue, pIn[i].m_vecValue, flTolerance, result))
                return DIFFERS;
        }
    } else {
        for (int i = 0; i < nCount; ++i) {
            if (!(pOut[i].m_vecValue == pIn[i].m_vecValue))
                return DIFFERS;
        }
    }
    return result;
}
