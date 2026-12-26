// src: RTTI (.?AVCDACClientUI@@, .?AVCClientUI@@, .?AVCClientUIBase@@, .?AVIClientUI@@,
//      .?AVIRenderHandler@@ in client.dll)
//      str "DACDashboard" @ 0xe39038, "DACDashboardRoot" @ 0xe38c78,
//      "file://{resources}/layout/dac_dashboard_root.xml" @ 0xe38c90,
//      "PostPanoramaRenderingPipeline" @ 0xe38c40, "gameui_preventescape" @ 0xe38c60
// Reconstructed Source 2 CDACClientUI dashboard setup method (1 RVA in client.dll, +509 B):
//   CDACClientUI::CreateDashboard (0x67aad0, 509 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_dac_ui.h"

// client.dll:0x67aad0 (509 B)
void CDACClientUI::CreateDashboard() {
    void* pParent = g_pDACDashboardMgr->GetParentHandle(1);
    IDACDashboardWindow* pWindow = g_pDACUIEngine->CreateWindow(
        0, 0, 640, 480, false, false, false, true, "DACDashboard", pParent);
    m_pDashboardWindow = pWindow;
    pWindow->SetZIndex(1000);
    pWindow->SetFlag1D0(true);
    pWindow->SetFlag1E0(true);
    pWindow->SetAspectRatio(16.0f / 9.0f);

    IDACDashboardRootHolder* pRoot = g_pDACDashboardMgr->CreateRootPanel("DACDashboardRoot", pWindow, true, true);
    pRoot->GetPanel()->SetLayer(7);
    pRoot->GetPanel()->BLoadLayout("file://{resources}/layout/dac_dashboard_root.xml", false, false);

    static CDACDashboardEventListener s_Listener;
    if (g_pDACUIEngine) {
        CDACUIDelegate del;
        del.m_pObj = &s_Listener;
        del.m_pFn = &OnDACDashboardEvent;
        uint16_t sym = g_SymDACDashboardReady;
        g_pDACUIEngine->RegisterEventHandler(&sym, &del);
    }

    GetDACDashboardHelper()->InitDashboard();
    g_pDACRenderPipelineMgr->RegisterRenderHandler(
        "PostPanoramaRenderingPipeline", -1, static_cast<IRenderHandler*>(this));
    g_pDACEngineAppId->ExecuteClientCmd("gameui_preventescape");
}
