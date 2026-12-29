// src: RTTI (.?AV?$CInterpolatedVarProceduralUsingOwnerLerp@UTransformHistory_t@@VCGameSceneNode@@@@)
// client.dll:0x720ab0 (316 B): CInterpolatedVarProceduralUsingOwnerLerp<TransformHistory_t, CGameSceneNode>::IsInterpolatedEqual

#include "source2/client_interpolated_var_owner_lerp.h"

union InterpTransformStackPtr_t {
    void* ptr;
    uintptr_t addr;
};

template <typename T, typename OwnerT>
bool CInterpolatedVarProceduralUsingOwnerLerp<T, OwnerT>::IsInterpolatedEqual(int32_t nTick, float flTime, int32_t nFlags) {
    (*GetOwnerHook())(m_pValue, m_nMaxCount, this);
    T* pCurrent = m_pValue;
    InterpTransformStackPtr_t raw;
    raw.ptr = _alloca((static_cast<size_t>(m_nMaxCount) * sizeof(T) + 0x1fu) & ~static_cast<size_t>(0x0fu));
    raw.addr = (raw.addr + 0x10u) & ~static_cast<uintptr_t>(0x0fu);
    T* pTemp = static_cast<T*>(raw.ptr);
    for (int32_t i = 0; i < m_nMaxCount; ++i) {
        ::new (&pTemp[i]) T();
    }
    InterpolateSample(nTick, pTemp, flTime, nFlags, 0);
    for (int32_t i = 0; i < m_nMaxCount; ++i) {
        if (!(pCurrent[i] == pTemp[i])) {
            return false;
        }
    }
    return true;
}

template bool CInterpolatedVarProceduralUsingOwnerLerp<TransformHistory_t, CGameSceneNode>::IsInterpolatedEqual(int32_t, float, int32_t);
