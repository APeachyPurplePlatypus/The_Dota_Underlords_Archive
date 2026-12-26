// src: RTTI (.?AVC_HLTVCamera@@ in client.dll:0x863960, 0x8639e0, 0x863b50)
// Reconstructed C_HLTVCamera methods: ~C_HLTVCamera, Init, Shutdown.

#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_hltv_camera.h"

// Instantiates C_HLTVCamera vtable & compiler-synthesized deleting dtor ??_GC_HLTVCamera@@UEAAPEAXI@Z (0x863960, 122 B).
C_HLTVCamera::C_HLTVCamera() = default;

static inline void ListenForHLTVEvent(CGameEventListener* pListener, const char* pszEvent) {
    IGameEventManager2* pMgr = g_pGameEventManager2;
    pListener->m_bRegisteredForEvents = true;
    pMgr->AddListener(pListener, pszEvent, false);
}

void C_HLTVCamera::Init() {
    if (m_bInitialized) {
        return;
    }

    CHLTVCameraDelegate fn;
    fn.m_pFunction = &HLTV_OnServerTickMsg;
    fn.m_pObject = DacInputGetPanelHandle(this);
    g_pHLTVNetMsgDispatcher->RegisterMessageHandler(&m_ClientMsgSink, &fn, g_pHLTVNetMsgDesc, 0);

    ListenForHLTVEvent(this, "game_newmap");
    ListenForHLTVEvent(this, "hltv_cameraman");
    ListenForHLTVEvent(this, "hltv_fixed");
    ListenForHLTVEvent(this, "hltv_chase");
    ListenForHLTVEvent(this, "hltv_message");
    ListenForHLTVEvent(this, "hltv_title");
    ListenForHLTVEvent(this, "hltv_versioninfo");

    Reset();

    IHLTVConVarSystem* pCVar = g_pHLTVConVarSystem;
    m_nLastTick = 0;
    m_bEntityPacketReceived = false;
    g_pTVTransmitAllConVar = pCVar->FindVar("tv_transmitall");
    m_bInitialized = true;
}

void C_HLTVCamera::Shutdown() {
    if (!m_bInitialized) {
        return;
    }

    CHLTVCameraDelegate fn;
    fn.m_pFunction = &HLTV_OnServerTickMsg;
    fn.m_pObject = DacInputGetPanelHandle(this);
    g_pHLTVNetMsgDispatcher->UnregisterMessageHandler(&m_ClientMsgSink, &fn, g_pHLTVNetMsgDesc);
    m_bInitialized = false;
}
