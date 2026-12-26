// src: str (12 Underlords client DAC UI/store/camera/HUD/net ConCommands in client.dll:0x106d10..0x6beee0)
//      reads client_command_args.h, client_dac_concommands.h, panorama_event.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_dac_ui_concommands.h"

// client.dll:0x106d10 (18 B)
void ConCmd_purchase_test_dev_store_rerun(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    DevStorePurchaseTestPrepare();
    DevStorePurchaseTestRerun();
}

// client.dll:0x107520 (26 B)
void ConCmd_purchase_test(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    StartDACStorePurchaseTest(GetDACStorePurchaseManager(), 10089u);
}

// client.dll:0x117d90 (49 B)
void ConCmd_dac_chat_wheel_hide(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (g_pDACChatWheelPanel) {
        HideDACChatWheelPanel(g_pDACChatWheelPanel);
        SetDACClientInputActionState(&g_DACClientInputState, 7, false);
    }
}

// client.dll:0x63c3c0 (31 B)
void ConCmd_dac_scroll_camera_up(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    ScrollDACCamera(GetDACCameraController(-1), 1);
}

// client.dll:0x63c3e0 (31 B)
void ConCmd_dac_scroll_camera_down(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    ScrollDACCamera(GetDACCameraController(-1), -1);
}

// client.dll:0x64a6d0 (46 B)
void ConCmd_dump_local_caches(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    DumpSOCacheByType(1, "User", false);
    DumpSOCacheByType(3, "Lobby", false);
}

// client.dll:0x65eb40 (66 B)
void ConCmd_dac_scroll_enemies_up(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    panorama::IUIEngine* pEngine = g_pUIEngine;
    pEngine->DispatchEventAsync(0.0f, CreateDACScrollEnemiesEvent(g_pDACHudEventSource, -1));
}

// client.dll:0x65eb90 (66 B)
void ConCmd_dac_scroll_enemies_down(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    panorama::IUIEngine* pEngine = g_pUIEngine;
    pEngine->DispatchEventAsync(0.0f, CreateDACScrollEnemiesEvent(g_pDACHudEventSource, 1));
}

// client.dll:0x65ee10 (61 B)
void ConCmd_dac_view_opponent(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    panorama::IUIEngine* pEngine = g_pUIEngine;
    pEngine->DispatchEventAsync(0.0f, CreateDACViewOpponentEvent(g_pDACHudEventSource));
}

// client.dll:0x65ee50 (61 B)
void ConCmd_dac_view_away(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    panorama::IUIEngine* pEngine = g_pUIEngine;
    pEngine->DispatchEventAsync(0.0f, CreateDACViewAwayEvent(g_pDACHudEventSource));
}

// client.dll:0x6bec10 (21 B)
void ConCmd_dac_client_msg_report(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    ReportDACClientMessages(GetDACClientNetStats());
}

// client.dll:0x6beee0 (21 B)
void ConCmd_dac_client_net_buffer_report(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    ReportDACClientNetBuffers(GetDACClientNetStats());
}
