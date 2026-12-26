// src: RTTI (.?AVCDACClientCore@@ in client.dll:0x64e0a0)
// Reconstructed CDACClientCore::UpdateStatusFlag.

#include "../../include/source2/client_dac_client_core.h"

void CDACClientCore::UpdateStatusFlag() {
    bool bActive = false;
    IDacCoreClientProvider* pClient = (g_nDacCoreMode == 2 && g_pDacCoreAltClient)
        ? g_pDacCoreAltClient
        : g_pDacCoreMainClient;
    IDacCoreMatchSession* pSession = pClient ? pClient->GetSession() : nullptr;

    if ((g_pDacCoreCVarA->m_nValue != 0 && pSession && pSession->IsConditionA()) ||
        (g_pDacCoreCVarB->m_nValue != 0 && pSession && pSession->IsConditionB())) {
        bActive = true;
    } else if (g_pDacCoreCVarC->m_nValue != 0 && g_pDacCoreOverlay && g_pDacCoreOverlay->IsConditionC()) {
        bActive = true;
    }

    if (g_bDacCoreStatusFlag != bActive) {
        g_bDacCoreStatusFlag = bActive;
    }
}
