// src: RTTI .?AV?$CInterpolatedVarArrayBase@... of CNetworkViewOffsetVector, Vector and QAngle; public Source SDK
//      game/client/interpolatedvar.h (Interpolate, RemoveEntriesPreviousTo).
// client.dll: InternalInterpolate 0x8d220 (CNetworkViewOffsetVector), 0x284d90 (Vector), 0x30a080 (QAngle), 277 B each. The procedural
// instances (0x257710 and others) also notify their second callback. RemoveEntriesPreviousTo is one out-of-line copy for all (0x8d100).
#include <malloc.h>

#include "source2/interpolated_var.h"
#include "source2/mathlib_types.h"

class CNetworkViewOffsetVector;
struct EnableRenderingInfo_t;
struct MeshGroupMaskInfo_t;
struct TransformHistory_t;
class AnimationOperationHistory_t;
class C_BaseAnimatingController;
class CGameSceneNode;
class CClothSnapshotState;
class CModelState;
class CCompositeParentSpaceState;
class CHistoryId;
class CAnimGraphHistoryInterpolationHook;
class CIKInterpolationState;
class CSkeletonInstance;

extern float g_flTickInterval; // src: client.dll:0x10a2cc8

// 16-byte aligned stack memory, same form as in source2/tier1/convar.h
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
        // The time, not the tick, is what the shipped code converts to int here.
        float flTickTime = TicksToTime(TimeToTicks(flCurrentTime));
        int nHistoryTicks = TimeToTicks(this->GetInterpolationAmount(nMode) + EXTRA_INTERPOLATION_HISTORY_STORED);
        RemoveEntriesPreviousTo(nMode, static_cast<int>(flTickTime) - nHistoryTicks - 1);
    }
    return result.m_nStatus;
}

// Unproven references of the two functions: 3 of 5 each (InternalSample, EvaluateInterpolation and the comparison).
#define INTERPOLATED_EQUAL_TOLERANCE 0.001f // guess: name; client.dll:0xece9ac

bool VectorsAreEqual(const Vector& a, const Vector& b, float flTolerance); // src: client.dll:0x30d310 guess: name
bool VectorsAreEqual(const QAngle& a, const QAngle& b, float flTolerance);

inline bool InterpolatedValuesAreEqual(const Vector& a, const Vector& b) { return VectorsAreEqual(a, b, INTERPOLATED_EQUAL_TOLERANCE); }
inline bool InterpolatedValuesAreEqual(const QAngle& a, const QAngle& b) { return VectorsAreEqual(a, b, INTERPOLATED_EQUAL_TOLERANCE); }

// True when interpolating at the given time gives the current value.
template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS>
bool CInterpolatedVarArrayBase<T, ALLOW_STATIC, PROCEDURAL, LERP_FUNCS>::IsInterpolatedEqual(int nMode, float flCurrentTime, int nInterpFlags) {
    if (PROCEDURAL) { // client.dll:0x257870
        int nCount = m_nMaxCountBits & 0x3F;
        T* pValue = m_pValue;
        CInterpolationLerpFuncs* pFuncs = this->GetLerpFuncs();
        pFuncs->m_pfnCopy(pFuncs->m_pContext, pValue, nCount, this);
    }
    int nElements = m_nMaxCountBits & 0x3F;
    T* pCurrent = m_pValue;
    T* pInterpolated = static_cast<T*>(stackalloc(nElements * sizeof(T)));
    InternalInterpolate(nMode, pInterpolated, flCurrentTime, nInterpFlags, 0);
    for (int i = 0; i < (m_nMaxCountBits & 0x3F); ++i) {
        if (!InterpolatedValuesAreEqual(pCurrent[i], pInterpolated[i]))
            return false;
    }
    return true;
}

#define INST_INTERPOLATE(T) \
    template int CInterpolatedVarArrayBase<T, false, false, CGlobalInterpolationLerpFuncs<T>>::InternalInterpolate(int, T*, float, int, int);

INST_INTERPOLATE(CNetworkViewOffsetVector)
INST_INTERPOLATE(Vector)
INST_INTERPOLATE(QAngle)

// The procedural instances (347 B): each is called by the recorded Interpolate wrapper of the same instance.
#define INST_INTERPOLATE_GLOBAL(T, ALLOW_STATIC) \
    template int CInterpolatedVarArrayBase<T, ALLOW_STATIC, true, CGlobalInterpolationLerpFuncs<T>>::InternalInterpolate(int, T*, float, int, int);
#define INST_INTERPOLATE_OWNER(T, ALLOW_STATIC, OWNER) \
    template int CInterpolatedVarArrayBase<T, ALLOW_STATIC, true, COwnerInterpolationLerpFuncs<T, OWNER>>::InternalInterpolate(int, T*, float, int, int);

INST_INTERPOLATE_GLOBAL(EnableRenderingInfo_t, false)                                    // client.dll:0x257710, server.dll:0xb1d70
INST_INTERPOLATE_OWNER(AnimationOperationHistory_t, true, C_BaseAnimatingController)     // client.dll:0x2a3a40
INST_INTERPOLATE_OWNER(CHistoryId, false, CAnimGraphHistoryInterpolationHook)            // client.dll:0x2d5b90
INST_INTERPOLATE_GLOBAL(float, true)                                                     // client.dll:0x60e810
INST_INTERPOLATE_OWNER(TransformHistory_t, false, CGameSceneNode)                        // client.dll:0x720430
INST_INTERPOLATE_GLOBAL(CCompositeParentSpaceState, false)                               // client.dll:0x7796e0
INST_INTERPOLATE_OWNER(CIKInterpolationState, false, CSkeletonInstance)                  // client.dll:0x7823b0
INST_INTERPOLATE_OWNER(CClothSnapshotState, false, CModelState)                          // client.dll:0x784040
INST_INTERPOLATE_GLOBAL(MeshGroupMaskInfo_t, false)                                      // client.dll:0x79d400, server.dll:0x7ab530

// Slot 33. The procedural instances (client.dll:0x257870, 0x79d560, server.dll:0xb1ed0, 0x7ab690) call InternalInterpolate out of line;
// with its body in this file the compiler expands it there, so they are not given here.
#define INST_IS_INTERPOLATED_EQUAL(T) \
    template bool CInterpolatedVarArrayBase<T, false, false, CGlobalInterpolationLerpFuncs<T>>::IsInterpolatedEqual(int, float, int);

INST_IS_INTERPOLATED_EQUAL(QAngle) // client.dll:0x30a6d0
INST_IS_INTERPOLATED_EQUAL(Vector) // client.dll:0x7e2ad0
