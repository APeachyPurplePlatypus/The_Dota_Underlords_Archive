#pragma once
#include "dac_definitions.h"
#include "dac_game_manager.h"

// src: guess - synergy lookup forwarder, macOS 0x382e80
static const DAC_SynergyData_t* LookupSynergy(int32_t keyword)
{
    return g_pDACGameManager->FindSynergyDefinition(keyword);
}
