#pragma once
// Elements of the vectors the save/restore system writes with a data description.
// src: RTTI CUtlVectorDataOps<CUtlVector<X>> (X = modifiedconvars_t, SaveRestoreBlockHeader_t, globalentity_t); member names, offsets and
//      field types: their data descriptions server.dll:0x069450, 0x062c90, 0x0639e0.
#include <stddef.h>
#include <stdint.h>

#include "tier1/utlsymbol.h"

struct datamap_t;

struct modifiedconvars_t {
    static datamap_t m_DataMap;

    char pszConvar[128];       // +0x000
    char pszCurrentValue[128]; // +0x080
    char pszOrgValue[128];     // +0x100
};
static_assert(sizeof(modifiedconvars_t) == 0x180, "modifiedconvars_t size");

struct SaveRestoreBlockHeader_t {
    static datamap_t m_DataMap;

    char m_sBlockName[32];   // +0x00 src: server.dll:0x734f50 (_V_strncpy len 0x20)
    int32_t m_locHeader = 0; // +0x20 src: server.dll:0x735a69; new elements start with zero (server.dll:0x7720c0)
    int32_t m_locBody = 0;   // +0x24 src: server.dll:0x73500c
};
static_assert(offsetof(SaveRestoreBlockHeader_t, m_locHeader) == 0x20, "SaveRestoreBlockHeader_t::m_locHeader");
static_assert(sizeof(SaveRestoreBlockHeader_t) == 0x28, "SaveRestoreBlockHeader_t size");

struct globalentity_t {
    static datamap_t m_DataMap;

    // guess: constructor; new elements get invalid names, state 0 and counter 0 (server.dll:0x7784e0)
    globalentity_t() : state(0), counter(0) {}

    CUtlSymbol name;      // +0x00
    CUtlSymbol levelName; // +0x02
    uint8_t state;        // +0x04 one byte (field type character); public SDK: GLOBALESTATE
    int32_t counter;      // +0x08
};
static_assert(offsetof(globalentity_t, counter) == 0x08, "globalentity_t::counter");
static_assert(sizeof(globalentity_t) == 0x0c, "globalentity_t size");
