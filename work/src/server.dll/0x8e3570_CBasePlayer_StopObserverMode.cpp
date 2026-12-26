// src: RTTI .?AVCBasePlayer@@ slot 458; str "specmenu", "specgui", "overview"; Source SDK game/server/player.cpp
//      CBasePlayer::StopObserverMode.
#include "source2/server_player_observer_ops.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBasePlayer, m_iObserverMode)

enum { PFLAG_OBSERVER = 1 << 3 };                  // public Source SDK player.h
enum { OBS_MODE_NONE = 0, OBS_MODE_DEATHCAM = 1 }; // public Source SDK shareddefs.h

// server.dll:0x8e3570 (164 B)
void CBasePlayerObserverOps::StopObserverMode() {
    m_bForcedObserverMode = false;
    m_afPhysicsFlags &= ~PFLAG_OBSERVER;

    if (m_iObserverMode == OBS_MODE_NONE)
        return;

    if (m_iObserverMode > OBS_MODE_DEATHCAM)
        m_iObserverLastMode = m_iObserverMode;

    SetNetworkVar<CBasePlayer_NetworkVar_m_iObserverMode>(m_iObserverMode, static_cast<uint8_t>(OBS_MODE_NONE));

    ShowViewPortPanel("specmenu", false);
    ShowViewPortPanel("specgui", false);
    ShowViewPortPanel("overview", false);
}
