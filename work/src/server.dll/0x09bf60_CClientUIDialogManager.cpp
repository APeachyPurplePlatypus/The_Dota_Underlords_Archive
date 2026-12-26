// src: RTTI (.?AVCClientUIDialogManager@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x09bf60 (61 B), 0x09bfa0 (53 B).
// Reconstructed Source 2 server CClientUIDialogManager methods (2 RVAs / 114 B):
//   Init (0x09bf60, 61 B), Shutdown (0x09bfa0, 53 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_client_ui_dialog_mgr.h"

// server.dll:0x09bf60 (61 B)
void CClientUIDialogManager::Init() {
    CClientUIDialogDelegate cb;
    cb.m_pObject = this;
    cb.m_pfnCallback = &CClientUIDialogManager::OnDialogMessage;
    g_pClientUIDialogDispatcher->RegisterListener(0, cb, g_pClientUIDialogEventType, 0);
}

// server.dll:0x09bfa0 (53 B)
void CClientUIDialogManager::Shutdown() {
    CClientUIDialogDelegate cb;
    cb.m_pObject = this;
    cb.m_pfnCallback = &CClientUIDialogManager::OnDialogMessage;
    g_pClientUIDialogDispatcher->UnregisterListener(0, cb, g_pClientUIDialogEventType);
}
