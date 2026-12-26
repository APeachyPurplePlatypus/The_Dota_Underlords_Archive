#pragma once
// src: RTTI (.?AVCDAC_GM_Classic@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_GM_Classic 0x98 [0 fields]);
//      disasm server.dll:0x1d7450 (255 B).
// Standalone Source 2 server CDAC_GM_Classic header.

#include "tier1/utlvector.h"
#include <initializer_list>
#include <stddef.h>
#include <stdint.h>

class CDACShopOddsVector {
public:
    CDACShopOddsVector(std::initializer_list<float> init); // src: server.dll:0x1dd510

    int32_t m_Size;
    float* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};
static_assert(sizeof(CDACShopOddsVector) == 0x18, "CDACShopOddsVector size");

// guess: name. Constructor as CDAC_IntVector in server_gamemodes.h.
class CDACExperienceVector {
public:
    CDACExperienceVector(std::initializer_list<int32_t> init); // src: server.dll:0x1f06d0

    int32_t m_Size;
    int32_t* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};
static_assert(sizeof(CDACExperienceVector) == 0x18, "CDACExperienceVector size");

// ---- CDAC_GM_Classic (schema server.dll.json: sizeof 0x98, 0 fields) ----
class CDAC_GM_Classic {
public:
    virtual ~CDAC_GM_Classic();
    CUtlVector<int> GetWaveRounds() const; // src: guess - server.dll:0x1d72b0, slot 92
    CDACExperienceVector GetXPTable();          // server.dll:0x1d73f0 (95 B), slot 84
    CDACShopOddsVector GetShopTierOdds() const; // server.dll:0x1d7450 (255 B)

    uint64_t m_nModeBase08;
    uint64_t m_nModeBase10;
    uint64_t m_nModeBase18;
    uint64_t m_nModeBase20;
    uint64_t m_nModeBase28;
    uint64_t m_nModeBase30;
    uint64_t m_nModeBase38;
    uint64_t m_nModeBase40;
    uint64_t m_nModeBase48;
    uint64_t m_nModeBase50;
    uint64_t m_nModeBase58;
    uint64_t m_nModeBase60;
    uint64_t m_nModeBase68;
    uint64_t m_nModeBase70;
    uint64_t m_nModeBase78;
    uint64_t m_nModeBase80;
    uint64_t m_nModeBase88;
    uint64_t m_nModeBase90;
};
static_assert(sizeof(CDAC_GM_Classic) == 0x98, "CDAC_GM_Classic size");
