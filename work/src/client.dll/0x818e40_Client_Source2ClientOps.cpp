// src: RTTI (.?AVC_BasePlayer@@ in client.dll)
//      schema (work/schemas/client.dll.json via frozen client_entities.h)
//      disasm client.dll:0x7dac90 (1 unchained fn, 206 B)
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_source2client_ops.h"

// client.dll:0x7dac90 (206 B)
void C_BasePlayerOps::OnPlayerPostDataChanged(int32_t nUpdateType) {
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    IHierarchyAnimController* pNotify = pSkel
        ? static_cast<IHierarchyAnimController*>(static_cast<void*>(pSkel->m_pAnimationController))
        : nullptr;
    pNotify->PreDataUpdate(this, nUpdateType);
    if (Hierarchy_PreDataChangeEvent(this, nUpdateType, &m_DataChangeEventRef)) {
        OnDataChangedNotify(nUpdateType);
    }
    if (nUpdateType == 0) {
        m_flFirstReceivedTime = g_pHierarchyEngineTime->GetLastTimeStamp();
        OnFirstReceived();
    }
    CGameSceneNode* pNode = m_pGameSceneNode;
    m_bAnimTimeChanged = false;
    m_bSimulationTimeChanged = false;
    const Vector* pOrigin = static_cast<const Vector*>(static_cast<const void*>(&pNode->m_vecOrigin));
    Vector* pOldOrigin = &m_vOldOrigin;
    pOldOrigin->x = pOrigin->x;
    pOldOrigin->y = pOrigin->y;
    pOldOrigin->z = pOrigin->z;
    m_flOldSimulationTime = m_flSimulationTime;
}
