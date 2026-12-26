// src: RTTI (.?AVC_FuncCombineBarrier@@ in client.dll:0x7f7af0)
// Reconstructed C_FuncCombineBarrier::OnDataChanged.

#include "../../include/source2/client_func_combine_barrier.h"

void C_FuncCombineBarrier::OnDataChanged() {
    if (m_pSceneObject) {
        bool bNoDraw = ((m_fEffects >> 5) & 1u) != 0;
        CBarrierSceneFilter filter;
        filter.m_nMask00 = 0;
        filter.m_nMask08 = 0;
        filter.m_nMask10 = 0;
        filter.m_nMask18 = 0;
        filter.m_nFlags1C = 0x07030000u;
        if (!bNoDraw) {
            if (m_eBarrierState == 0) {
                filter.m_nMask00 = 0x10u;
            } else if (m_eBarrierState == 1) {
                filter.m_nMask00 = 0x20u;
            }
        }
        m_pSceneObject->SetFilter(&filter);
    }
    FuncCombineBarrier_UpdateEffects(this);
}
