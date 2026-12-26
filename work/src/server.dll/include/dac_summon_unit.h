#pragma once
// How an ability puts a new unit on the board during a combat: CDAC_NPC::CreateNPCByIndex with a fresh entity index.
// src: server.dll:0x2aecf0, expanded in 0x2c0040, 0x11ebd0 and 0x121d40
// Include dac_entity_spawner.h first.

extern int g_nNextEphemeralEntityIndex; // src: server.dll:0x114e558. guess: name

// src: str "AllocateEphemeralServerEntIndex" (dac_shareddefs.cpp:98)
inline int AllocateEphemeralServerEntIndex()
{
    AssertTextAt(DACGameRules()->m_pRoundCombat, "DACGameRules()->GetCurrentCombat()", DAC_SHAREDDEFS_CPP, 98);
    int nIndex = g_nNextEphemeralEntityIndex;
    g_nNextEphemeralEntityIndex += 2;
    return nIndex;
}

struct CDACUnitState;

// server.dll:0x2ae870 (1147 B), str "CDAC_NPC::CreateNPCByIndex"; a static member of CDAC_NPC, declared as a free function here because the class is in
// server_entities.h. The seventh argument is not read; guess: parameter names
CDAC_NPC* CDAC_NPC_CreateNPCByIndex(int nUnitID, int nEntIndex, int nRank, int nTeam, const Vector* pOrigin, const QAngle* pAngles,
                                    const CUtlVector<int>* pItems, CDAC_NPC* pSummonOwner, const CDACUnitState* pUnitState);

// guess: name (Dota API GetCursorPosition). By value: the copy stands between the angles and the team in the order of the arguments
inline Vector GetCastPosition(const CDAC_Ability* pAbility)
{
    return pAbility->m_vCastPosition;
}

// server.dll:0x2aecf0 (288 B), the function after CreateNPCByIndex; the link expands it in most callers. The empty list (0x12d2538) is its own static
// object. A static member of CDAC_NPC as well; guess: name
CDAC_NPC* SummonUnit(int nUnitID, int nRank, int nTeam, const Vector& vecOrigin, const QAngle& angFacing, CDAC_NPC* pSummonOwner);
