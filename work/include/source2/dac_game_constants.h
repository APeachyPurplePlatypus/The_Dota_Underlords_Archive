#pragma once
// CDACGameConstants (client): the game constants the server sends in CMsgClientConnectionStarted.game_constants.
// src: str "CDACGameConstants::DestroyConstants()", "CDACGameConstants::OnClientConnectionStarted() -- creating constants";
//      destructor client.dll:0x69a450, creation client.dll:0x69a590 (allocates 0x98 bytes, initialises the members and
//      then copies the message into them)
// The includer adds the generated dac_gamemessages.pb.h to its include path (/I work/protos/gen).
#include <stddef.h>
#include <stdint.h>

#include "dac_gamemessages.pb.h"
#include "source2/tier1/utlvector.h"
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log
extern int g_nLogChannelGameRules; // src: client.dll:0x115ac8c (as in client_game_rules.h)

class CDACGameConstants;
const CDACGameConstants* DACGameConstants(); // src: str assertion site client.dll:0xe41918

// guess: member names, from the message fields 0x69a590 copies
class CDACGameConstants {
public:
    struct UnitTierChances_t { // guess: name; 0x69a590 copies five floats of UnitChances.chance
        enum { NUM_TIERS = 5 };
        float m_flChance[NUM_TIERS];
    };

    ~CDACGameConstants(); // src: client.dll:0x69a450

    static void OnClientConnectionStarted(const CMsgClientConnectionStarted_GameConstants& msg); // src: client.dll:0x69a590
    static void DestroyConstants(); // expanded in client.dll:0x66d650 and 0x6c0950

    CMsgGameModeSettings m_GameModeSettings;          // +0x00
    CUtlVector<int32_t> m_vecPlayerExperienceTable;   // +0x28
    CUtlVector<UnitTierChances_t> m_vecUnitTierChances; // +0x40
    int32_t m_nExperiencePurchaseGoldCost = 0;        // +0x58
    int32_t m_nExperiencePurchaseAmount = 0;          // +0x5c
    int32_t m_nMaxInterestGold = 0;                   // +0x60
    int32_t m_nInterestGoldDivisor = 1;               // +0x64
    bool m_bWinMattersForItemRewards = false;         // +0x68
    bool m_bHasNeutralRounds = false;                 // +0x69
    CUtlVector<int32_t> m_vecLootRoundNumbers;        // +0x70
    int32_t m_nUnderlordSelectionRound;               // +0x88
    float m_flKillMultiplier = 1.0f;                  // +0x8c
    uint32_t m_unPrestigeLevel = 0;                   // +0x90
};
static_assert(offsetof(CDACGameConstants, m_vecPlayerExperienceTable) == 0x28, "CDACGameConstants::m_vecPlayerExperienceTable");
static_assert(offsetof(CDACGameConstants, m_vecLootRoundNumbers) == 0x70, "CDACGameConstants::m_vecLootRoundNumbers");
static_assert(offsetof(CDACGameConstants, m_flKillMultiplier) == 0x8c, "CDACGameConstants::m_flKillMultiplier");
static_assert(sizeof(CDACGameConstants) == 0x98, "CDACGameConstants size");

extern CDACGameConstants* g_pDACGameConstants; // src: client.dll:0x10aee68; guess: name

inline void CDACGameConstants::DestroyConstants() {
    // The shipped severity is 1, which tier1/utlmemory.h names LS_WARNING.
    if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, LS_WARNING))
        LoggingSystem_Log(g_nLogChannelGameRules, LS_WARNING, "CDACGameConstants::DestroyConstants()\n");
    delete g_pDACGameConstants;
    g_pDACGameConstants = nullptr;
}
