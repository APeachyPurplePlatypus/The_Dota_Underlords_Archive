#pragma once

#include "server_gamemodes.h"

class CMsgGameModeState;

// src: schema - server.dll CDAC_GM_TechPrototypeA (known prefix)
class CDAC_GM_TechPrototypeA : public CDACGameMode {
public:
    virtual void WriteGameModeState(CMsgGameModeState* state);

    int32_t m_nRoundsRemaining; // +0x10
};
