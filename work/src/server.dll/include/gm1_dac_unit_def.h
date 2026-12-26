#pragma once
// Unit definition access as CDAC game code inlines it.
// src: server.dll 0x356720, 0x31a640, 0x319ab0 and ~40 more callers share the sequence
//      `g_pDACGameRules ? g_pDACGameManager->FindUnitDefinition(pUnit->m_nUnitID) : nullptr`
//      (the game-rules singleton is only tested for existence).
#include "../../../include/source2/server_gamemodes.h"
#include "../../../include/source2/server_dac_gamerules_w20.h"

// guess: name; in the shipped source this is most likely a CDAC_NPC member.
inline const DACUnitDef* GetUnitDef(const CDAC_NPC* pUnit)
{
    return g_pDACGameRules ? g_pDACGameManager->FindUnitDefinition(pUnit->m_nUnitID) : nullptr;
}
