// src: RTTI (.?AVC_RagdollManager@@ in client.dll:0x7ff820)
// Reconstructed C_RagdollManager::OnDataChanged.

#include "../../include/source2/client_ragdoll_manager.h"

void C_RagdollManager::OnDataChanged(int32_t updateType) {
    BaseEntity_OnDataChanged(this, updateType);
    g_pRagdollLRUManager->m_nMaxRagdollCount = m_iCurrentMaxRagdollCount;
}
