// src: RTTI CInterpolatedVarArrayBase<CNetworkViewOffsetVector, false, false,
//      CGlobalInterpolationLerpFuncs<CNetworkViewOffsetVector>>, client.dll:0x619390.
// src: guess - slot 36 copies the current values before invoking slot 35.
#include "source2/client_wrapped_interpolated_var.h"
#include <string.h>

template <typename T>
void CWrappedInterpolatedVarCore::CopyLatchValues(T* pOut) {
    if (UsesBulkLatchCopy()) {
        memcpy(pOut, m_pValue, GetLatchValueCount() * sizeof(T));
    } else {
        for (int i = 0; i < GetLatchValueCount(); ++i) {
            pOut[i] = static_cast<const T*>(m_pValue)[i];
        }
    }
    v35();
}

template void CWrappedInterpolatedVarCore::CopyLatchValues(CNetworkViewOffsetVector*);
