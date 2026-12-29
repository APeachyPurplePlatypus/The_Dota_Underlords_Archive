// src: RTTI .?AVCSource2Client@@ (vtable client.dll:0xe82b28, slot 31); str "screenshot";
//      public Source SDK 2013 cdll_client_int.cpp (CHLClient::HudUpdate) & hud.cpp (CHud::Think).
#include "source2/client_entities.h"
#include "source2/client_hud_element.h"
#include "source2/client_voice_status.h"
#include "source2/clientmode_shared.h"
#include "source2/gcsdk_util_p20.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/loop_mode_game_class.h"

extern bool g_bClientInputActive; // src: client.dll:0x118dad1 guess: name

static inline float GetVoiceUpdateCurTime() {
    CGlobalVarsClient* pVar = g_pClientGlobalVars;
    if (!pVar) {
        return 0.0f;
    }
    return pVar->m_bInitialized ? pVar->m_flCurTime : pVar->m_flInterpolatedFrameTime;
}

// client.dll:0x81b940 (455 B, 7 chunks)
void CSource2Client::HudUpdate(bool bActive) {
    (void)bActive;
    GCSDK::CRTime::UpdateRealTime();

    if (!g_bClientInputActive) {
        g_pClientMode->UpdateClientMode();
        return;
    }

    if (!g_pHudGameSystem) {
        return;
    }

    GCSDK::CRTime::UpdateRealTime();

    CVoiceStatus* pVoice = g_VoiceStatus;
    if (GetVoiceUpdateCurTime() - pVoice->m_LastUpdateServerState > 1.0f) {
        pVoice->UpdateServerState(false);
    }

    CHudState* pHud = GetHud(-1);
    pHud->m_bActive = g_pEngineClient->IsInGame() &&
                      (!g_pLoopModeGameSharedState || !g_pLoopModeGameSharedState->IsPaused());

    FOR_EACH_MAP_FAST(pHud->m_HudList, i) {
        CHudElement* pElement = pHud->m_HudList[i]->m_pElement;
        bool bVisible = pElement->ShouldDraw();
        pElement->SetActive(bVisible);
        pElement->OnThink();
    }

    if (pHud->m_flScreenShotTime > 0.0f && pHud->m_flScreenShotTime < ReadClientCurTime()) {
        g_pEngineClient->ClientCmd_Unrestricted(0, "screenshot");
        pHud->m_flScreenShotTime = -1.0f;
    }

    g_pClientMode->UpdateClientMode();
}
