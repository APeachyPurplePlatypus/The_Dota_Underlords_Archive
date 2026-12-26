#pragma once
// src: RTTI .?AVCDAC_Item_TestSwarm@@; schema (field names and offsets), registered in server.dll:0x257830
#include "source2/dac_item_dtors.h"
#include "tier1/utlvector.h"

class CDAC_Item_TestSwarm : public CDAC_Item {
public:
    void SpawnSwarm(); // server.dll:0x252c10; guess: name

    int32_t m_nUnitID;                 // +0x578 schema
    bool m_bHasStarted;                // +0x57c schema
    CUtlVector<int32_t> m_vecSwarmCount; // +0x580 schema
};
static_assert(offsetof(CDAC_Item_TestSwarm, m_nUnitID) == 0x578, "CDAC_Item_TestSwarm::m_nUnitID");
static_assert(sizeof(CDAC_Item_TestSwarm) == 0x598, "CDAC_Item_TestSwarm size");
