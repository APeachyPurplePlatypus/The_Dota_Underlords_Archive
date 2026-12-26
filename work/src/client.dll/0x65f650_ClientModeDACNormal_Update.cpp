// src: RTTI .?AVClientModeDACNormal@@ (vtable client.dll:0xe2e2b8, slot 52)
#include "0x830580_ClientModeShared_StraightLine.cpp" // ClientModeShared::Update (client.dll:0x82f920), expanded here
#include "source2/client_dac_ui.h"
#include "source2/interfaces/iengineservicemgr.h"

extern IEngineServiceMgr* g_pEngineServiceMgr; // src: client.dll:0x111bed8

// client.dll:0x65f650
void ClientModeDACNormal::Update() {
    void* pInputContext = g_pDACDashboardMgr->GetParentHandle(0);
    void* pWindow = g_pEngineServiceMgr->GetEngineWindow();
    g_pDACInputStackSystem->SetMouseCapture(pInputContext, pWindow);
    g_pDACInputStackSystem->SetCursorVisible(pInputContext, true);
    ClientModeShared::Update();
}
