#pragma once
// Pseudo-random roll of the modifier handlers (worker h5, 2026-11-29).
// src: mac552 server 0x551af0 (out of line there, 30+ callers; e.g. CDAC_Modifier_CriticalStrike 0x6304b0 calls it as
//      (m_nCritChance, 6, GetParent())): parameters (unsigned chance, int id, unit); id 0 -> RandomInt(1, 100) <= chance;
//      null unit -> false; 100 -> true; 0 -> false; else the running chance kept per id in CDAC_NPC::m_mapPseudoRandom.
// guess: name RollPseudoRandomPercentage (public Dota API name of the same operation; no string in this binary).
// On Windows the helper is expanded at every call site (server.dll:0x310b70 and the other PRD handlers).
// LINK-TIME NOTE: the expansion calls CUtlHashMapLarge<int, float>::InsertUnconstructed (server.dll:0x2d95c0), whose
// third parameter (bAllowDupes) the Windows link removed: callers of this helper are link-time shapes.
#include "dac_modifier_events.h"

extern ConVar dota_random_strength; // src: server.dll:0x1274a80 (str "dota_random_strength", default "0.35", stub 0x373f0)

inline bool RollPseudoRandomPercentage(uint32_t unChance, int nPseudoRandomID, CDAC_NPC* pUnit)
{
    if (nPseudoRandomID == 0)
        return RandomInt(1, 100) <= (int)unChance;
    if (!pUnit)
        return false;
    if (unChance == 100)
        return true;
    if (unChance == 0)
        return false;
    int i = pUnit->m_mapPseudoRandom.Insert(nPseudoRandomID, (float)unChance);
    float flCurrent = pUnit->m_mapPseudoRandom[i];
    bool bSuccess = flCurrent > RandomFloat(0.0f, 100.0f);
    if (bSuccess)
        pUnit->m_mapPseudoRandom[i] = flCurrent - (100.0f - (float)unChance) * dota_random_strength.GetFloat();
    else
        pUnit->m_mapPseudoRandom[i] = (float)unChance * dota_random_strength.GetFloat() + flCurrent;
    return bSuccess;
}
