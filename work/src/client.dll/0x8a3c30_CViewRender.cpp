// src: RTTI (.?AVCViewRender@@, .?AVIViewRender@@ in client.dll)
// Reconstructed Source 2 CViewRender methods (client.dll, 2 RVAs / +208 B):
//   CopySavedViewSetup (0x8a3ed0, 45 B),
//   SetPostProcessHandle (0x8ab0f0, 163 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_viewrender.h"

// client.dll:0x8a3ed0 (45 B)
void CViewRender::CopySavedViewSetup() {
    m_bInSetupView = true;
    m_ViewSetup.CopyFrom(&m_SavedViewSetup);
    m_bInSetupView = false;
}

// client.dll:0x8ab0f0 (163 B)
void CViewRender::SetPostProcessHandle(const CVrStrongHandle& hNew) {
    m_hPostProcess.Assign(hNew.m_pBinding);
}
