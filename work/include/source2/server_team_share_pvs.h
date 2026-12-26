#pragma once
// src: str server.dll:0xf290f0 (stored name of CUtlRBTree<struct TeamSharePVS_t, unsigned short, bool (*)(...)>); the tree is local
//      to the function with the profile name "RecomputePVSInformation" (server.dll:0x84e190).
#include <stddef.h>
#include <stdint.h>

#include "tier1/utlvector.h"

// guess: name and members; the visibility data one entry points to (server.dll:0x84e130 reads the vector)
struct TeamPVSClusters_t {
    uint8_t m_Head[0x18];            // +0x00 // RULE-EXCEPTION: filler-member, not read by a recorded function
    CUtlVector<uint32_t> m_Clusters; // +0x18
};
static_assert(offsetof(TeamPVSClusters_t, m_Clusters) == 0x18, "TeamPVSClusters_t::m_Clusters");

// guess: member names
struct TeamSharePVS_t {
    int32_t m_nTeam;                      // +0x00 guess: compared first
    const TeamPVSClusters_t* m_pClusters; // +0x08
};
static_assert(sizeof(TeamSharePVS_t) == 0x10, "TeamSharePVS_t size");
