// src: RTTI (.?AV?$CInterpolatedVarProceduralUsingOwnerLerp@VCHistoryId@@VCAnimGraphHistoryInterpolationHook@@@@,
//      .?AV?$CInterpolatedVarProceduralUsingOwnerLerp@UTransformHistory_t@@VCGameSceneNode@@@@
//      in client.dll:0x2d09a0, 0x2d1100, 0x720230, 0x720d70)
// Reconstructed Source 2 CInterpolatedVarProceduralUsingOwnerLerp<T, OwnerT> methods.

#include "../../include/source2/client_interpolated_var_owner_lerp.h"

// client.dll:0x2d09a0 (177 B, CHistoryId), 0x720230 (173 B, TransformHistory_t)
template <typename T, typename OwnerT>
void CInterpolatedVarProceduralUsingOwnerLerp<T, OwnerT>::Setup(void* pVar, int32_t nType) {
    (void)pVar;
    m_fType = static_cast<uint8_t>(nType & 7);
    if (m_pValue) {
        g_pMemAlloc->Free(m_pValue);
    }
    m_pValue = new T[m_nMaxCount];
    memset(m_pValue, 0, static_cast<size_t>(m_nMaxCount) * sizeof(T));
}

// client.dll:0x720d70 (100 B, TransformHistory_t)
template <typename T, typename OwnerT>
int32_t CInterpolatedVarProceduralUsingOwnerLerp<T, OwnerT>::GetTransformDebugWidth() {
    if (g_nTransformHistoryDebugWidth == -1) {
        CInterpFixedStringBuf buf;
        buf.Format("[h] %8llx (%-30.30s) <%3.3s> [loc] %-33.33s [abs] %-33.33s [ang] %-33.33s [s] %5.3f",
                   0ULL, "", "", "", "", "", 1.0);
        g_nTransformHistoryDebugWidth = buf.m_nLength;
    }
    return g_nTransformHistoryDebugWidth;
}

union InterpAlignedStackPtr_t {
    void* ptr;
    uintptr_t addr;
};

// client.dll:0x2d1100 (320 B, CHistoryId)
template <typename T, typename OwnerT>
bool CInterpolatedVarProceduralUsingOwnerLerp<T, OwnerT>::CompareHistoryIdInterpolated(int32_t nTick, float flTime, int32_t nFlags) {
    (*GetOwnerHook())(m_pValue, m_nMaxCount, this);
    T* pCurrent = m_pValue;
    InterpAlignedStackPtr_t raw;
    raw.ptr = _alloca((static_cast<size_t>(m_nMaxCount) * sizeof(T) + 0x1fu) & ~static_cast<size_t>(0x0fu));
    raw.addr = (raw.addr + 0x10u) & ~static_cast<uintptr_t>(0x0fu);
    T* pTemp = static_cast<T*>(raw.ptr);
    for (int32_t i = 0; i < m_nMaxCount; ++i) {
        ::new (&pTemp[i]) T();
    }
    InterpolateSample(nTick, pTemp, flTime, nFlags, 0);
    for (int32_t i = 0; i < m_nMaxCount; ++i) {
        if ((pCurrent[i].m_flTime - pTemp[i].m_flTime) >= 1.0e-6f) {
            return false;
        }
    }
    return true;
}

template void CInterpolatedVarProceduralUsingOwnerLerp<CHistoryId, CAnimGraphHistoryInterpolationHook>::Setup(void*, int32_t);
template bool CInterpolatedVarProceduralUsingOwnerLerp<CHistoryId, CAnimGraphHistoryInterpolationHook>::CompareHistoryIdInterpolated(int32_t, float, int32_t);
template void CInterpolatedVarProceduralUsingOwnerLerp<TransformHistory_t, CGameSceneNode>::Setup(void*, int32_t);
template int32_t CInterpolatedVarProceduralUsingOwnerLerp<TransformHistory_t, CGameSceneNode>::GetTransformDebugWidth();
