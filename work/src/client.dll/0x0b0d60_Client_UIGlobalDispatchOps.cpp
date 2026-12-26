// src: disasm (client.dll:0x0b0d60, 0x1a7ce0, 0x125e30, 0x1b6700, 0x1b6720, 0x0d60b0, 0x0bda40, 0x0cd110, 0x0f4920, 0x15f170)
// Client UI global service & panel event dispatchers.

#include "source2/client_ui_global_dispatch_ops.h"

bool CClientUIGlobalDispatchPanel::OnSelectLobbyItem(uint16_t nItemId) {
    if (!g_pClientUILobbyServiceState) {
        EnsureClientUILobbyServiceInitialized();
    }
    g_pClientUILobbyService->SelectLobbyItem(nItemId);
    return true;
}

bool CClientUIGlobalDispatchPanel::OnToggleInvertedOption(bool bEnabled) {
    SetClientUIOptionBool(&g_ClientUIOptionConVarTarget, !bEnabled);
    RefreshAfterOptionToggle();
    return true;
}

bool CClientUIGlobalDispatchPanel::OnResetBoardViewMode() {
    GetClientUIBoardPanelInstance()->SetBoardViewMode(0);
    return true;
}

bool CClientUIGlobalDispatchPanel::OnTriggerBoardActionA() {
    GetClientUIBoardPanelInstance();
    TriggerClientUIBoardActionA();
    return true;
}

bool CClientUIGlobalDispatchPanel::OnTriggerBoardActionB() {
    GetClientUIBoardPanelInstance();
    TriggerClientUIBoardActionB();
    return true;
}

bool CClientUIGlobalDispatchPanel::OnApplyForwardedFlag(void* pUnused, bool bVal) {
    (void)pUnused;
    ApplyToggleFlag(bVal);
    return true;
}

bool CClientUIGlobalDispatchPanel::OnDispatchPointerTarget(void* const* ppTarget) {
    DispatchClientUIDerefTarget(*ppTarget);
    return true;
}

bool CClientUIGlobalDispatchPanel::OnApplySecondaryIndex(void* pUnused, int32_t nIndex) {
    (void)pUnused;
    ApplySecondaryIndex(nIndex);
    return true;
}

bool CClientUIGlobalDispatchPanel::OnResetDisplayModeA() {
    ResetDisplayModeA(0);
    return true;
}

bool CClientUIGlobalDispatchPanel::OnResetDisplayModeB() {
    ResetDisplayModeB(0);
    return true;
}
