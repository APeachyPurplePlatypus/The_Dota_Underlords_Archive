// src: str "CLoopModeGame::OnClientPauseSimulate" (event registration around client.dll:0x73993d: the name follows the function in
//      each registration). guess: name of the interpolation function. OnClientPreSimulate (0x73cb20) is parked:
//      work/nearmiss/client.dll/0x73cb20_wave18_loopmode_pre_simulate.cpp. Area game.
#include "source2/loopmodegame.h"
#include "source2/client_entities.h"

// client.dll:0x7c9be0: str "Interpolation Phase '%s'", "cl_updaterate"
void UpdateInterpolationPhase(int nPhase, float flCurTime);

// client.dll:0x73cab0
void CLoopModeGame::OnClientPauseSimulate(const EventClientPauseSimulate_t& msg)
{
    UpdateInterpolationPhase(0, ReadClientCurTime());
    if (m_bClientSimulationPaused != true)
        m_bClientSimulationPaused = true;
}
