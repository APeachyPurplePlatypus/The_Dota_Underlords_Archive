#pragma once
// Health set by a modifier on a living unit, never below one.
// src: server.dll:0x2257a0 (Armlet), 0x158e50 and 0x158c90 (Soul Catcher) have the same three steps in line. guess: name
#include "../../../include/source2/dac_npc_modifiers.h"
#include "../../../include/source2/server_health_component.h"

inline void SetHealthAboveZero(CDAC_NPC* pUnit, int32_t nHealth)
{
    if (pUnit->m_lifeState == LIFE_ALIVE)
        pUnit->SetHealth(nHealth < 1 ? 1 : nHealth);
}
