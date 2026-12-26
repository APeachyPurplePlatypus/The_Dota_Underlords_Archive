// src: RTTI (.?AVC_PointValueRemapper@@ in client.dll:0x8792f0, 0x8793d0)
// Reconstructed C_PointValueRemapper methods: OnDataChanged, ClientThink.

#include "../../include/source2/client_point_value_remapper.h"

// forceinline: CGlobalVarsBase::curtime accessor inlined in shipped client.dll:0x8792f0 and 0x8793d0
static __forceinline float GetRemapperCurTimeFrom(CValueRemapperGlobalVars* pGlobals) {
    if (!pGlobals) {
        return 0.0f;
    }
    if (!pGlobals->m_bAccessChecked && !pGlobals->m_bInSimulation && pGlobals->m_pfnAccessCheck) {
        pGlobals->m_pfnAccessCheck(1);
    }
    return pGlobals->m_flCurTime;
}

// forceinline: CGlobalVarsBase::curtime accessor inlined in shipped client.dll:0x8792f0 and 0x8793d0
static __forceinline float GetRemapperCurTime() {
    return GetRemapperCurTimeFrom(g_pRemapperGlobalVars);
}

void C_PointValueRemapper::OnDataChanged(int32_t nUpdateType) {
    Remapper_BaseOnDataChanged(this, nUpdateType);
    if (nUpdateType == 0) {
        g_RemapperThinkList.SetNextClientThink(GetEntityHandle(), 0, &Remapper_ClientThinkThunk, -1293.0f);
        return;
    }
    bool bDisabled = m_bDisabled;
    if (m_bDisabledOld != bDisabled) {
        m_bDisabledOld = bDisabled;
        if (bDisabled) {
            CValueRemapperGlobalVars* pGlobals = g_pRemapperGlobalVars;
            m_bFirstUpdate = true;
            m_flPreviousValue = -1.0f;
            m_flPreviousUpdateTickTime = GetRemapperCurTimeFrom(pGlobals);
        }
    }
}

void C_PointValueRemapper::ClientThink() {
    float flFrameTime = g_pRemapperGlobalVars->m_flFrameTime;
    if (GetRemapperCurTime() - m_flPreviousUpdateTickTime > 0.05f) {
        m_flPreviousUpdateTickTime = GetRemapperCurTime();
    }
    if (!m_bDisabled && m_bUpdateOnClient && UpdateRemapValue(flFrameTime)) {
        if (!m_bEngaged) {
            m_bEngaged = true;
        }
    } else {
        if (m_bEngaged) {
            m_bEngaged = false;
        }
        UpdateMomentum(flFrameTime);
    }
}
