#pragma once
// Control point updates that the combat replay does not record.
// src: about 35 functions of server.dll store 0 to 0x114dde0 before CGameParticleManager::SetParticleControl and 1 after
//      it; 0x16b760 has two calls in a row with the stores 0, 0, 1, so each call restores the flag itself.
//      CDAC_ParticleManager::SendParticleManagerMessage (0x2ccb50) reads the flag for update messages. guess: names
#include "../../../include/source2/server_dac_particlemgr.h"

extern bool g_bTrackParticleUpdates; // src: server.dll:0x114dde0

inline void SetParticleControlUntracked(int32_t nParticle, int32_t nControlPoint, const Vector& vecValue)
{
    g_bTrackParticleUpdates = false;
    g_pDACParticleManager->SetParticleControl(nParticle, nControlPoint, vecValue);
    g_bTrackParticleUpdates = true;
}
