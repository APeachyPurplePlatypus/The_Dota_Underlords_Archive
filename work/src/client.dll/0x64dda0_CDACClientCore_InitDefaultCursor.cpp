// src: RTTI (.?AVCDACClientCore@@ in client.dll); str ("resource/cursor/cursor_default.bmp");
//      guess - InitDefaultCursor initializes event schema selections and default game cursor once (client.dll:0x64dda0, 346 B).
#define CLIENT_DLL
#include "source2/client_dac_client_core.h"
#include "source2/client_dac_ui.h"
#include "source2/interfaces/iinputsystem.h"
#include "include/w181_dac_event_schema.h"

// client.dll:0x64dda0 (346 B, 3 chained chunks)
void CDACClientCore::InitDefaultCursor() {
    static bool s_bInitialized = false;
    if (s_bInitialized) {
        return;
    }
    s_bInitialized = true;

    CDACEventSchema::GetActiveSchema()->LoadSelectedUnderlord();
    CDACEventSchema::GetActiveSchema()->LoadActiveChallengeSlot();

    void* hCursor = g_pInputSystem->LoadCursorFromFile("resource/cursor/cursor_default.bmp", nullptr);
    g_pDACInputStackSystem->SetDefaultCursorIcon(hCursor);
    g_pInputSystem->SetCursorIcon(hCursor, nullptr);
    g_pInputSystem->SetStandardCursorIcon(1, hCursor);

    void* pCtx0 = g_pDACDashboardMgr->GetParentHandle(0);
    g_pDACInputStackSystem->SetCursorIcon(pCtx0, 1, hCursor);
    void* pCtx1 = g_pDACDashboardMgr->GetParentHandle(1);
    g_pDACInputStackSystem->SetCursorIcon(pCtx1, 1, hCursor);
    void* pCtx4 = g_pDACDashboardMgr->GetParentHandle(4);
    g_pDACInputStackSystem->SetCursorIcon(pCtx4, 1, hCursor);
}
