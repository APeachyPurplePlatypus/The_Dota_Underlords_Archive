#pragma once
// src: str ("purchase_test_dev_store_rerun", "purchase_test", "+dac_chat_wheel_hide",
//           "dac_scroll_camera_up", "dac_scroll_camera_down", "dump_local_caches", "User", "Lobby",
//           "dac_scroll_enemies_up", "dac_scroll_enemies_down",
//           "dac_view_opponent", "dac_view_away", "dac_client_msg_report",
//           "dac_client_net_buffer_report" in client.dll)
//      disasm client.dll:0x106d10, 0x107520, 0x117d90, 0x63c3c0, 0x63c3e0, 0x64a6d0,
//             0x65eb40, 0x65eb90, 0x65ee10, 0x65ee50, 0x6bec10, 0x6beee0
// Canonical Source 2 Underlords client DAC UI/store/camera/HUD/net ConCommand declarations
// (reads client_command_args.h, client_dac_concommands.h, panorama_event.h 100% read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_command_args.h"
#include "client_dac_concommands.h"
#include "panorama_event.h"

// Dev store purchase test helpers (client.dll:0x106d10, 0x107520)
extern void DevStorePurchaseTestPrepare();                           // src: client.dll:0x1069f0
extern void DevStorePurchaseTestRerun();                             // src: client.dll:0x106810
class CDACStorePurchaseManager;
extern CDACStorePurchaseManager* GetDACStorePurchaseManager();       // src: client.dll:0x1008c0
extern void StartDACStorePurchaseTest(CDACStorePurchaseManager* pMgr, uint32_t nDefIndex); // src: client.dll:0x105450

// Chat wheel & DAC input state helpers (client.dll:0x117d90)
class CDACChatWheelPanel;
class CDACClientInputState;
extern CDACChatWheelPanel* g_pDACChatWheelPanel;                     // src: client.dll:0x1131b00
extern CDACClientInputState g_DACClientInputState;                   // src: client.dll:0x1158aa0
extern void HideDACChatWheelPanel(CDACChatWheelPanel* pPanel);       // src: client.dll:0x117090
extern void SetDACClientInputActionState(CDACClientInputState* pState, int32_t nAction, bool bPressed); // src: client.dll:0x64f1a0

// DAC camera scroll helper (client.dll:0x63c3c0, 0x63c3e0; reuses CDACCameraController from client_dac_concommands.h)
extern void ScrollDACCamera(CDACCameraController* pCam, int32_t nDelta); // src: client.dll:0x63c2a0

// Panorama async event dispatch & HUD view helpers (client.dll:0x65eb40, 0x65eb90, 0x65ee10, 0x65ee50)
// The engine is ::g_pUIEngine (panorama/iuiengine.h): DispatchEvent slot 50, DispatchEventAsync slot 51.
class CDACHudEventSource;
extern CDACHudEventSource* g_pDACHudEventSource;                     // src: client.dll:0x1131c08
extern panorama::IUIEvent* CreateDACScrollEnemiesEvent(CDACHudEventSource* pSrc, int32_t nDelta); // src: client.dll:0x139dd0
extern panorama::IUIEvent* CreateDACViewOpponentEvent(CDACHudEventSource* pSrc);                  // src: client.dll:0x1382b0
extern panorama::IUIEvent* CreateDACViewAwayEvent(CDACHudEventSource* pSrc);                      // src: client.dll:0x138460

// DAC client network statistics reporters (client.dll:0x6bec10, 0x6beee0)
class CDACClientNetStats;
extern CDACClientNetStats* GetDACClientNetStats();                   // src: client.dll:0x6be050
extern void ReportDACClientMessages(CDACClientNetStats* pStats);     // src: client.dll:0x6be930
extern void ReportDACClientNetBuffers(CDACClientNetStats* pStats);   // src: client.dll:0x6bec30

// 12 DAC UI / Store / Camera / HUD / Net ConCommand callbacks
void ConCmd_purchase_test_dev_store_rerun(const CCommandContext& ctx, const CCommand& args); // src: client.dll:0x106d10
void ConCmd_purchase_test(const CCommandContext& ctx, const CCommand& args);                 // src: client.dll:0x107520
void ConCmd_dac_chat_wheel_hide(const CCommandContext& ctx, const CCommand& args);           // src: client.dll:0x117d90
void ConCmd_dac_scroll_camera_up(const CCommandContext& ctx, const CCommand& args);          // src: client.dll:0x63c3c0
void ConCmd_dac_scroll_camera_down(const CCommandContext& ctx, const CCommand& args);        // src: client.dll:0x63c3e0
void ConCmd_dump_local_caches(const CCommandContext& ctx, const CCommand& args);             // src: client.dll:0x64a6d0
void ConCmd_dac_scroll_enemies_up(const CCommandContext& ctx, const CCommand& args);         // src: client.dll:0x65eb40
void ConCmd_dac_scroll_enemies_down(const CCommandContext& ctx, const CCommand& args);       // src: client.dll:0x65eb90
void ConCmd_dac_view_opponent(const CCommandContext& ctx, const CCommand& args);             // src: client.dll:0x65ee10
void ConCmd_dac_view_away(const CCommandContext& ctx, const CCommand& args);                 // src: client.dll:0x65ee50
void ConCmd_dac_client_msg_report(const CCommandContext& ctx, const CCommand& args);         // src: client.dll:0x6bec10
void ConCmd_dac_client_net_buffer_report(const CCommandContext& ctx, const CCommand& args);  // src: client.dll:0x6beee0
