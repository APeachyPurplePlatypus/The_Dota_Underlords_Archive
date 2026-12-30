#include "source2/client_active_interp_list.h"

// src: guess - register the view offset for interpolation in each applicable history.
template <>
void CWrappedInterpolatedVarStorage<CNetworkViewOffsetVector>::ApplyLatchSlot(int32_t nSlot) {
    constexpr int simulationLatch = 0x20;
    constexpr int primarySlot = 0;
    constexpr int simulationSlot = 1;
    if (!m_bEnabled || (nSlot != primarySlot && (nSlot != simulationSlot || !(m_Var.m_nInterpFlags & simulationLatch))))
        return;

    for (;;) {
        ActiveInterpList& list = g_ActiveInterpVars[nSlot][m_Var.GetTimeIndex()];
        WrappedInterpEntry entry;
        entry.m_pOwner = this;
        entry.m_pCallback = m_pHistoryCallback;
        entry.m_pContext = m_pHistoryContext;
        entry.m_pVar = &m_Var;
        if (!m_Var.HasHistory(nSlot)) {
            m_Var.SetInActiveList(nSlot, true);
            list.Insert(entry);
        }
        if (nSlot != simulationSlot)
            break;
        nSlot = primarySlot;
    }
}
