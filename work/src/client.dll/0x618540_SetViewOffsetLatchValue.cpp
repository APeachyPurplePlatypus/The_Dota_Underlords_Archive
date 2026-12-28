// src: RTTI CInterpolatedVarArrayBase<CNetworkViewOffsetVector, false, false,
//      CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>>, client.dll:0x618540.
// src: guess - slot 37 sets the current values before invoking slot 35.
#include "source2/client_wrapped_interpolated_var.h"
#include <string.h>

template <typename T>
void CWrappedInterpolatedVarCore::SetLatchValues(const T* pValues) {
    const int count = GetLatchValueCount();
    if (UsesBulkLatchCopy()) {
        memcpy(m_pValue, pValues, count * sizeof(T));
    } else {
        for (int i = 0; i < count; ++i) {
            static_cast<T*>(m_pValue)[i] = pValues[i];
        }
    }
    v35();
}

template void CWrappedInterpolatedVarCore::SetLatchValues(const CNetworkViewOffsetVector*);
