#include "source2/client_dac_ui.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_dac_concommands.h"
#include "source2/tier0/dbg.h"

// src: str at client.dll:0xe38d00, assertion records 0xe42140 and 0xe42178
void CDACClientUI::CreateHUD() {
    static const char sourceFile[] = R"(C:\buildworker\dac_rel_win64\build\src\game\client\dac\dac_clientui.cpp)";
    AssertAt(!CDAC_UI_Hud::GetInstance(), sourceFile, 200);
    AssertAt(!m_pWindowHUD, sourceFile, 201);

    if (LoggingSystem_IsChannelEnabled(g_nDACClientLogChannel, LS_WARNING)) {
        LoggingSystem_Log(g_nDACClientLogChannel, LS_WARNING, "CDACClientUI::CreateHUD()\n");
    }

    void* parent = g_pDACDashboardMgr->GetParentHandle(1);
    m_pWindowHUD = g_pDACUIEngine->CreateWindow(
        0, 0, 640, 480, false, false, false, true, "DACGameUI", parent);
    m_pWindowHUD->SetZIndex(1003);
    m_pWindowHUD->SetFlag1D0(false);
    m_pWindowHUD->SetFlag1E0(2);
    m_pWindowHUD->SetAspectRatio(16.0f / 9.0f);

    IDACDashboardRootHolder* root = g_pDACDashboardMgr->CreateRootPanel("DACGameUIRoot", m_pWindowHUD, true, true);
    root->GetPanel()->SetLayer(7);
    root->GetPanel()->RemoveAndDeleteChildren();
    root->GetPanel()->BLoadLayout("file://{resources}/layout/dac_gameui_root.xml", true, false);
}
