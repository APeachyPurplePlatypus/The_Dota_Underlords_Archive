// src: server.dll CEnvInstructorHint, automatic start (see the header). Area game.
#include "source2/server_env_instructor_hint.h"

// server.dll:0x8214c0. guess: name. Spawn (0x8213d0) registers it with the hint and its range (m_fRange); 0x8131d0
// keeps the callback in a list with a squared distance. It runs the ShowHint input for the player who came near.
bool ShowHintToNearPlayer(CEnvInstructorHint* pHint, CBaseEntity* pPlayer) {
    inputdata_t inputdata;
    inputdata.pActivator = pPlayer;
    inputdata.pCaller = pHint;
    pHint->InputShowHint(inputdata);
    return false;
}
