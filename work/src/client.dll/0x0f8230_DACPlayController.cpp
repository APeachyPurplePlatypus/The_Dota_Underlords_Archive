// src: str - client.dll:0x0f8230
#include "dac_gcmessages_common.pb.h"
#include "source2/shared_engine_helpers_g13.h"
#include "source2/client_dac_play_controller.h"
#include "source2/interfaces/ivengineclient2.h"

CDAC_PlayController::CDAC_PlayController()
    : m_eMatchMode(0), m_eGameMode(1), m_nUnk08(0),
      m_bSteamAuthRequired(false), m_bSteamTwoFactorRequired(false),
      m_bSteamLoginPending(false), m_bSteamLoginFailed(false), m_nSteamContextId(0),
      m_bUnk40(false), m_nUnk48(0), m_unSpectateAccountID(0)
{
    if (LoggingSystem_IsChannelEnabled(g_nLogChannelPlayController, LS_WARNING))
        LoggingSystem_Log(g_nLogChannelPlayController, LS_WARNING, "CDAC_PlayController::CDAC_PlayController()\n");

    g_pEngineClient->RegisterClientStatsCallback(reinterpret_cast<void*>(&LoginToSteamCallback));
}

// src: guess - returns the process-wide play controller
CDAC_PlayController* DACPlayController()
{
    static CDAC_PlayController controller;
    return &controller;
}
