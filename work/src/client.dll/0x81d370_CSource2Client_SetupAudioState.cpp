// src: RTTI .?AVCSource2Client@@ (client.dll vtable 0xe82b28); Source SDK cdll_client_int.cpp for the public names
//   SetupAudioState (0x81d370, 257 B; slot 51)
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/clientmode_shared.h"
#include "../../include/source2/tier1/convar.h"

extern IClientMode* g_pClientModes[]; // src: client.dll:0x1162128 (one split screen slot)

// guess: name; the client mode of a split screen slot (-1 is the first one).
inline IClientMode* GetClientModeForSlot(CSplitScreenSlot nSlot) {
    int32_t nIndex = nSlot.m_Data;
    if (nIndex == -1) {
        nIndex = 0;
    }
    if (nIndex < 0 || nIndex >= 1) {
        return nullptr;
    }
    return g_pClientModes[nIndex];
}

extern Vector g_vecMainViewOrigin[1]; // src: client.dll:0x1179d78 (Source SDK view.cpp)
extern QAngle g_vecMainViewAngles[1]; // src: client.dll:0x1179d88

// guess: names; a fixed listener that replaces the view (all zero in the image).
struct ListenerOverride_t {
    bool m_bEnabled;    // +0x00
    Vector m_vecOrigin; // +0x04
    QAngle m_angAngles; // +0x10
};
extern ListenerOverride_t g_ListenerOverride; // src: client.dll:0x10bf988

// client.dll:0x81d370 (257 B)
void CSource2Client::SetupAudioState(AudioState_t* pState, CSplitScreenSlot nSlot) {
    pState->m_Origin = g_vecMainViewOrigin[nSlot.m_Data];
    pState->m_Angles = g_vecMainViewAngles[nSlot.m_Data];
    GetListenerVectors(nSlot, &pState->m_vecListenerA, &pState->m_vecListenerB);
    IClientMode* pClientMode = GetClientModeForSlot(nSlot);
    if (pClientMode) {
        pClientMode->OverrideAudioState(pState);
    }
    if (g_ListenerOverride.m_bEnabled) {
        pState->m_Origin = g_ListenerOverride.m_vecOrigin;
        pState->m_Angles = g_ListenerOverride.m_angAngles;
    }
}
