// src: RTTI (.?AV?$CInterpolatedVarArrayBase@VCNetworkViewOffsetVector@@$0A@$0A@V?$CGlobalInterpolationLerpFuncs@VCNetworkViewOffsetVector@@@@@@)
// client.dll:0x618380 (435 B): CInterpolatedVarArrayBase<CNetworkViewOffsetVector, false, false, CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>>::IsInterpolatedEqual
#include <malloc.h>
#include <new>

#include "source2/client_wrapped_interpolated_var.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/interpolated_var.h"

extern float g_flTickInterval; // src: client.dll:0x10a2cc8

#define stackalloc(_size) ((void*)((((uintptr_t)_alloca((((_size) + 16) + 15) & ~15)) + 16) & ~(uintptr_t)15))

#define INTERPOLATE_REMOVE_OLD_ENTRIES 1 // guess: name
#define EXTRA_INTERPOLATION_HISTORY_STORED 0.05f // public Source SDK

inline int TimeToTicks(float flTime) { return static_cast<int>(flTime / g_flTickInterval + 0.5f); }
inline float TicksToTime(int nTicks) { return static_cast<float>(nTicks) * g_flTickInterval; }

template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
int CInterpolatedVarArrayBase<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS>::InternalInterpolate(int nMode, T* pOut, float flCurrentTime,
                                                                                           int nInterpFlags, int nExtra) {
    InterpQueryOut result;
    InterpSampleState state;
    if (!InternalSample(nMode, &state, flCurrentTime, nInterpFlags, &result))
        this->CopyToOutput(pOut);
    else
        EvaluateInterpolation(nMode, pOut, flCurrentTime, &state);

    if (nExtra & INTERPOLATE_REMOVE_OLD_ENTRIES) {
        if (PROCEDURAL) {
            int nCount = m_nMaxCountBits & 0x3F;
            CInterpolationUpdateFuncs* pFuncs = this->GetUpdateFuncs();
            pFuncs->m_pfnUpdated(pFuncs->m_pContext, pOut, nCount, this, 0);
        }
        float flTickTime = TicksToTime(TimeToTicks(flCurrentTime));
        int nHistoryTicks = TimeToTicks(this->GetInterpolationAmount(nMode) + EXTRA_INTERPOLATION_HISTORY_STORED);
        RemoveEntriesPreviousTo(nMode, static_cast<int>(flTickTime) - nHistoryTicks - 1);
    }
    return result.m_nStatus;
}

inline bool InterpolatedValuesAreEqual(const CNetworkViewOffsetVector& a, const CNetworkViewOffsetVector& b) {
    Vector v1 = a.GetValue();
    Vector v2 = b.GetValue();
    return VectorsAreEqual(v1, v2, 0.01f);
}

template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
bool CInterpolatedVarArrayBase<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS>::IsInterpolatedEqual(int nMode, float flCurrentTime, int nInterpFlags) {
    T* pCurrent = m_pValue;
    T* pInterpolated = static_cast<T*>(stackalloc((m_nMaxCountBits & 0x3F) * sizeof(T)));
    for (int i = 0; i < (m_nMaxCountBits & 0x3F); ++i) {
        new (&pInterpolated[i]) T();
    }
    InternalInterpolate(nMode, pInterpolated, flCurrentTime, nInterpFlags, 0);
    for (int i = 0; i < (m_nMaxCountBits & 0x3F); ++i) {
        if (!InterpolatedValuesAreEqual(pInterpolated[i], pCurrent[i]))
            return false;
    }
    return true;
}

template bool CInterpolatedVarArrayBase<CNetworkViewOffsetVector, false, false, CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>>::IsInterpolatedEqual(int, float, int);
