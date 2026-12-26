#pragma once

#include "tier1_containers.h"

// src: guess - client.dll:0x823c30 takes the 32-bit think context in r8d.
// Passing a CUtlStringToken by value matches the default context in both
// C_DAC_Underlord::SpawnFromKeyValues and C_DAC_NPC::UpdateOnRemove.
struct CClientThinkList {
    void SetNextClientThink(CBaseHandle handle, CUtlStringToken context, void (*fn)(), float time);
};
extern CClientThinkList g_ClientThinkList; // client.dll:0x10bda30
