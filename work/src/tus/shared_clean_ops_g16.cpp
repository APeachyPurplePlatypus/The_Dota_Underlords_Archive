// src: disasm server.dll / client.dll / host.dll clean shared 2-DLL & 3-DLL utilities (17 rows)
#include "source2/shared_clean_ops_g16.h"

void CSimSequenceSetupLayerOps::SetupLayer(int32_t nSeq, float flCycle, SimSeqEntityHandle hEnt) {
    m_bActive = true;
    void* pModel = *m_ppModel;
    void* pPose = SimSeqBuildLayerPose(m_pOwner, nSeq, &pModel, flCycle, m_pDesc, hEnt.GetEntryIndex(), false, 1);
    if (pPose) {
        SimSeqApplyPose(m_pOwner, pPose, m_ppModel, -1);
    }
}

void* InvokeDelegateThunk5(DelegateThunk5Fn_t pfn, void* pArg1, void* pArg2, void* pArg3, void* pArg4) {
    return pfn(pArg1, pArg2, pArg3, pArg4);
}

void InitSharedTypeSlot3() {
    g_nSharedTypeSlot3 = QuerySharedTypeSlotCount(3) + 1;
}

void InitSharedTypeSlot6() {
    g_nSharedTypeSlot6 = QuerySharedTypeSlotCount(6) + 1;
}

int32_t CSharedTargetForwarder::ForwardToTarget(void* /*pUnused*/, void* pArg) {
    ProcessSharedTargetArg(m_pTarget, pArg);
    return 1;
}

void CContainedHealthComponentHelper::DestroyContained() {
    PreDestroyContained();
    ReleaseContainedComponentPool(g_pContainedComponentPool);
}

bool CheckSharedBoolFlag(void* pObj, void* pKey, bool bDefault) {
    return QuerySharedFlagRaw(pObj, pKey, bDefault ? 1 : 0) != 0;
}

void InitSharedBoolSetting() {
    g_bSharedBoolSetting = QuerySharedBoolSetting();
}
