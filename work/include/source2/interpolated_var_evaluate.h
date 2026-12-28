#pragma once
// The value of an interpolated variable between two entries of its history, or beyond the newest one.
// src: public Source SDK interpolatedvar.h (Interpolate, _Interpolate, _Extrapolate, TimeFixup_Hermite) and lerp_functions.h
#include <math.h>

#include "source2/convar_bitbuf_p21.h"
#include "source2/interpolated_var.h"
#include "source2/tier1_kv_bitbuf_p22.h"

extern float g_flTickInterval;              // src: client.dll:0x10a2cc8
extern float g_flMaxExtrapolationTime;      // src: client.dll:0x10a2cc0, 0.25 like cl_extrapolate_amount of the public SDK. guess: name
extern bool g_bInterpolationExtrapolates;   // src: client.dll:0x113097c, CInterpolationContext::s_bAllowExtrapolation of the public SDK
extern int32_t g_nInterpolationLastTick;    // src: client.dll:0x1130978, CInterpolationContext::s_flLastTimeStamp of the public SDK

#define MIN_INTERPOLATION_AMOUNT 0.000001f // public SDK, client.dll:0xece978

template <class T>
inline T Lerp(float flPercent, const T& from, const T& to) {
    return from + (to - from) * flPercent;
}

// The current value is not used (public SDK), so the shipped link drops it from the callers
template <class T>
inline T Lerp_Hermite(const T& /*current*/, float t, const T& p0, const T& p1, const T& p2) {
    T d1 = p1 - p0;
    T d2 = p2 - p1;
    float tSqr = t * t;
    float tCube = t * tSqr;
    T output = p1 * (2 * tCube - 3 * tSqr + 1);
    output += p2 * (-2 * tCube + 3 * tSqr);
    output += d1 * (tCube - 2 * tSqr + t);
    output += d2 * (tCube - tSqr);
    return output;
}

template <class T>
inline T LoopingLerp(float flPercent, const T& from, const T& to) {
    return to * flPercent + from * (1.0f - flPercent);
}

template <class T>
inline T LoopingLerp_Hermite(const T& current, float flPercent, const T& previous, const T& from, const T& to) {
    return Lerp_Hermite(current, flPercent, previous, from, to);
}

// A cycle from 0 to 1 that goes the short way around
template <>
inline float LoopingLerp<float>(float flPercent, const float& flStart, const float& flEnd) {
    float flFrom = flStart;
    float flTo = flEnd;
    if (fabsf(flTo - flFrom) >= 0.5f) {
        if (flFrom < flTo)
            flFrom += 1.0f;
        else
            flTo += 1.0f;
    }
    float s = flTo * flPercent + flFrom * (1.0f - flPercent);
    s = s - static_cast<int>(s);
    if (s < 0.0f)
        s = s + 1.0f;
    return s;
}

template <class T>
inline T ExtrapolateInterpolatedVarType(const T& oldValue, const T& newValue, float flDivisor, float flExtrapolationAmount) {
    return newValue;
}

inline float ExtrapolateInterpolatedVarType(const float& oldValue, const float& newValue, float flDivisor, float flExtrapolationAmount) {
    return Lerp(1.0f + flExtrapolationAmount * flDivisor, oldValue, newValue);
}

// One value between two entries. An owner has one function for both kinds of elements: client.dll:0x2a5f30 and 0x731650 have no test for
// the looping bit, but keep the register of the bit. guess: names
template <typename T>
inline void LerpElement(CGlobalInterpolationLerpFuncs<T>*, T& out, float flFraction, const T& from, const T& to) {
    out = Lerp(flFraction, from, to);
}

template <typename T>
inline void LoopingLerpElement(CGlobalInterpolationLerpFuncs<T>*, T& out, float flFraction, const T& from, const T& to) {
    out = LoopingLerp(flFraction, from, to);
}

template <typename T, typename Owner>
inline void LerpElement(COwnerInterpolationLerpFuncs<T, Owner>* pOwner, T& out, float flFraction, const T& from, const T& to) {
    LerpWithOwner(reinterpret_cast<Owner*>(pOwner), &out, flFraction, from, to);
}

template <typename T, typename Owner>
inline void LoopingLerpElement(COwnerInterpolationLerpFuncs<T, Owner>* pOwner, T& out, float flFraction, const T& from, const T& to) {
    LerpWithOwner(reinterpret_cast<Owner*>(pOwner), &out, flFraction, from, to);
}

template <typename T>
inline void LerpElement_Hermite(CGlobalInterpolationLerpFuncs<T>*, T& out, float flFraction, const T& previous, const T& from, const T& to) {
    out = Lerp_Hermite(out, flFraction, previous, from, to);
}

template <typename T>
inline void LoopingLerpElement_Hermite(CGlobalInterpolationLerpFuncs<T>*, T& out, float flFraction, const T& previous, const T& from, const T& to) {
    out = LoopingLerp_Hermite(out, flFraction, previous, from, to);
}

template <typename T, typename Owner>
inline void LerpElement_Hermite(COwnerInterpolationLerpFuncs<T, Owner>* pOwner, T& out, float flFraction, const T& previous, const T& from, const T& to) {
    LerpHermiteWithOwner(reinterpret_cast<Owner*>(pOwner), &out, out, flFraction, previous, from, to);
}

template <typename T, typename Owner>
inline void LoopingLerpElement_Hermite(COwnerInterpolationLerpFuncs<T, Owner>* pOwner, T& out, float flFraction, const T& previous, const T& from, const T& to) {
    LerpHermiteWithOwner(reinterpret_cast<Owner*>(pOwner), &out, out, flFraction, previous, from, to);
}

template <typename T>
inline void ExtrapolateElement(CGlobalInterpolationLerpFuncs<T>*, T& out, const T& oldValue, const T& newValue, float flDivisor, float flExtrapolationAmount) {
    out = ExtrapolateInterpolatedVarType(oldValue, newValue, flDivisor, flExtrapolationAmount);
}

// The value of an owner does not move on
template <typename T, typename Owner>
inline void ExtrapolateElement(COwnerInterpolationLerpFuncs<T, Owner>*, T& out, const T&, const T& newValue, float, float) {
    out = newValue;
}

template <typename T, bool A, bool P, typename L>
void CInterpolatedVarArrayBase<T, A, P, L>::InterpolateEntries(T* pOut, float flFraction, const InterpSampleEntry_t* pStart, const InterpSampleEntry_t* pEnd) {
    if (flFraction == 0.0f)
        pEnd = pStart;
    else if (flFraction == 1.0f)
        pStart = pEnd;

    L* pFuncs = this->GetInterpolationFuncs();
    if (pStart == pEnd) {
        for (int i = 0; i < (m_nMaxCountBits & 0x3F); ++i)
            pOut[i] = pEnd->Values<T>()[i];
        return;
    }
    uint32_t nElementBit = 1;
    for (int i = 0; i < (m_nMaxCountBits & 0x3F); ++i, nElementBit <<= 1) {
        if (m_nLoopingMask & nElementBit)
            LoopingLerpElement(pFuncs, pOut[i], flFraction, pStart->Values<T>()[i], pEnd->Values<T>()[i]);
        else
            LerpElement(pFuncs, pOut[i], flFraction, pStart->Values<T>()[i], pEnd->Values<T>()[i]);
    }
}

template <typename T, bool A, bool P, typename L>
void CInterpolatedVarArrayBase<T, A, P, L>::ExtrapolateEntries(T* pOut, const InterpSampleEntry_t* pOld, const InterpSampleEntry_t* pNew, float flDestinationTime,
                                                               float flMaxExtrapolationTime) {
    if (pOld->m_nTick == pNew->m_nTick || flDestinationTime <= pNew->m_nTick * g_flTickInterval) {
        for (int i = 0; i < (m_nMaxCountBits & 0x3F); ++i)
            pOut[i] = pNew->Values<T>()[i];
        return;
    }
    float flTime = flDestinationTime - pNew->m_nTick * g_flTickInterval;
    float flExtrapolationAmount = flTime < flMaxExtrapolationTime ? flTime : flMaxExtrapolationTime;
    float flDivisor = 1.0f / ((pNew->m_nTick - pOld->m_nTick) * g_flTickInterval);
    for (int i = 0; i < (m_nMaxCountBits & 0x3F); ++i) {
        const T* pNewValues = pNew->Values<T>();
        const T* pOldValues = pOld->Values<T>();
        ExtrapolateElement(this->GetInterpolationFuncs(), pOut[i], pOldValues[i], pNewValues[i], flDivisor, flExtrapolationAmount);
    }
}

// The oldest entry is moved so that both intervals are equally long, like TimeFixup_Hermite of the public SDK
inline void FixUpHermiteTime(InterpSampleEntry_t* pPrevious, const InterpSampleEntry_t* pStart, const InterpSampleEntry_t* pEnd) {
    int nInterval = pEnd->m_nTick - pStart->m_nTick;
    if (nInterval > 0 && nInterval != pStart->m_nTick - pPrevious->m_nTick)
        pPrevious->m_nTick = pStart->m_nTick - nInterval;
}

template <typename T, bool A, bool P, typename L>
void CInterpolatedVarArrayBase<T, A, P, L>::InterpolateHermite(T* pOut, float flFraction, InterpSampleEntry_t* pPrevious, const InterpSampleEntry_t* pStart,
                                                               const InterpSampleEntry_t* pEnd) {
    CMainThreadAllocGuard allocGuard;
    FixUpHermiteTime(pPrevious, pStart, pEnd);
    L* pFuncs = this->GetInterpolationFuncs();
    uint32_t nElementBit = 1;
    for (int i = 0; i < (m_nMaxCountBits & 0x3F); ++i, nElementBit <<= 1) {
        const T& previous = pPrevious->Values<T>()[i];
        const T& start = pStart->Values<T>()[i];
        const T& end = pEnd->Values<T>()[i];
        if (m_nLoopingMask & nElementBit)
            LoopingLerpElement_Hermite(pFuncs, pOut[i], flFraction, previous, start, end);
        else
            LerpElement_Hermite(pFuncs, pOut[i], flFraction, previous, start, end);
    }
}

template <typename T, bool A, bool P, typename L>
void CInterpolatedVarArrayBase<T, A, P, L>::EvaluateInterpolation(int nMode, T* pOut, float flCurrentTime, InterpSampleState* pState) {
    if (pState->m_bHermite) {
        InterpolateHermite(pOut, pState->m_flLerpFraction, &pState->m_Oldest, &pState->m_Older, &pState->m_Newer);
    } else if (pState->m_bNewestEntryOnly) {
        // The server is behind the client: the value moves on with its last velocity, for a limited time
        CHistoryRingBuffer<T>* pHistory = GetHistory(nMode);
        if (g_bInterpolationExtrapolates && pState->m_Older.m_nTick != 0 && pHistory->m_flInterpolationAmount > MIN_INTERPOLATION_AMOUNT &&
            g_nInterpolationLastTick <= pState->m_Older.m_nTick) {
            ExtrapolateEntries(pOut, &pState->m_Older, &pState->m_Newer, flCurrentTime - pHistory->m_flInterpolationAmount, g_flMaxExtrapolationTime);
        } else {
            InterpolateEntries(pOut, pState->m_flLerpFraction, &pState->m_Older, &pState->m_Newer);
        }
    } else {
        InterpolateEntries(pOut, pState->m_flLerpFraction, &pState->m_Older, &pState->m_Newer);
    }
}
