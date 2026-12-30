// src: RTTI (.?AVCDACClientCore@@ in client.dll:0x64dae0, 645 B);
//      str ("Steam isn't running. You need to be logged in to Steam to play this game.",
//           "Alert", "p4lib", "VP4003", "DAC", "DAC Resource Manifest",
//           "@panorama_frame_limit_microseconds", "@panorama_hsbc_through_fast_path",
//           "r_texture_streaming_timesliced", "r_texture_stream_throttle_count", "gameui_activated");
//      imp (tier0.dll!Plat_MessageBox, tier0.dll!Plat_ExitProcess).
#include "source2/client_dac_client_core.h"
#include "source2/client_dac_key_bindings.h"
#include "source2/client_ui_global_dispatch_ops.h"
#include "source2/interfaces/iapplication.h"
#include "source2/interfaces/inetworksystem.h"
#include "source2/interfaces/iresourcesystem.h"
#include "source2/tier1/convar.h"

extern "C" {
__declspec(dllimport) void Plat_MessageBox(const char* pTitle, const char* pMessage);
__declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int nCode);
}

class ISteamClient;
extern ISteamClient* g_pSteamClient; // src: client.dll:0x10c9d18 (checked non-null after InitSteamNetworking)

class CDACClientDeviceInfo;
CDACClientDeviceInfo& ClientDeviceInfo(); // src: client.dll:0x641f30
void LoadClientSyncStorage();             // src: client.dll:0x640e20; str "client_sync_storage.soc"; guess: name

void CDACClientCore::Init() {
    g_pNetworkSystem->InitSteamNetworking();
    if (!g_pSteamClient) {
        Plat_MessageBox("Alert", "Steam isn't running. You need to be logged in to Steam to play this game.");
        Plat_ExitProcess(0);
    }

    g_pApplication->AddSystem("p4lib", "VP4003");

    HResourceManifest hManifest =
        g_pResourceSystem->CreateNamedResourceManifest("DAC", 1, "DAC Resource Manifest", -1);
    IResourceSystem* pResourceSystem = g_pResourceSystem;
    m_pRenderTarget = hManifest;
    pResourceSystem->BlockingLoadResourceManifest(hManifest);

    static ConVarRef panorama_frame_limit_microseconds("@panorama_frame_limit_microseconds");
    panorama_frame_limit_microseconds.SetValue(100000);

    static ConVarRef panorama_hsbc_through_fast_path("@panorama_hsbc_through_fast_path");
    panorama_hsbc_through_fast_path.SetValue(1);

    static ConVarRef r_texture_streaming_timesliced("r_texture_streaming_timesliced");
    r_texture_streaming_timesliced.SetValue(0);

    static ConVarRef r_texture_stream_throttle_count("r_texture_stream_throttle_count");
    r_texture_stream_throttle_count.SetValue(100);

    g_DACKeyBindingManager.LoadKeyBindings();
    g_DACKeyBindingManager.ApplyKeyBindings();
    g_DACKeyBindingManager.m_bRegisteredForEvents = true;
    g_DACKeyBindingManager.m_nGameUIActivated =
        g_pGameEventManager2->AddListener(&g_DACKeyBindingManager, "gameui_activated", false);
    g_DACKeyBindingManager.m_bChanged = false;

    ClientDeviceInfo();
    LoadClientSyncStorage();
    EnsureClientUILobbyServiceInitialized();
}
