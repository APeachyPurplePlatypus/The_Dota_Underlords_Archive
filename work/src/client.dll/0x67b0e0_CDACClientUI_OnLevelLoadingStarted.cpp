// src: RTTI .?AVCDACClientUI@@ (vtable client.dll:0xe42258, slot 14)
#include "source2/client_dac_ui.h"

const int32_t k_nUIStateLoading = 1; // guess: name

// client.dll:0x67b0e0
void CDACClientUI::OnLevelLoadingStarted(const char* pszLevelName, const char* pszParam, bool bParam) {
    SetUIState(k_nUIStateLoading);
    m_bActive = true;
    for (int32_t i = 0; i < m_vecHandlers.m_Size; ++i)
        m_vecHandlers.m_pMemory[i]->OnActivate(pszLevelName, pszParam, bParam);
}
