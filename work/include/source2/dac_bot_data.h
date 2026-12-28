#ifndef SOURCE2_DAC_BOT_DATA_H
#define SOURCE2_DAC_BOT_DATA_H
// Bot definitions of the balance data (bots.vdacdefs). Both classes are complete.
// src: RTTI .?AUDAC_BotData_t@@, .?AUDAC_BotDifficulty_t@@ (host.dll), both : IDACGameDefinition
// src: loaders host.dll:0x1b9a10 (DAC_BotData_t) and 0x1ba0f0 (DAC_BotDifficulty_t): offsets, element types and the KV3 keys
// src: guess - member names: the KV3 keys in member spelling; m_pszName, m_nID and m_pKeyValues as in the other definitions
#include <stddef.h>
#include <stdint.h>

#include "dac_definitions.h"
#include "tier1/utlvector.h"

struct DAC_BotData_t : public IDACGameDefinition {
    int32_t m_nID;                          // +0x08
    const char* m_pszName;                  // +0x10
    bool m_bAllowCombines;                  // +0x18
    bool m_bAllowLevel3;                    // +0x19
    bool m_bFollowRandomBoughtSynergies;    // +0x1a
    bool m_bSellObsolete;                   // +0x1b
    bool m_bKeepCombineds;                  // +0x1c
    int32_t m_nMaxLevelToBuy;               // +0x20
    int32_t m_nMaxUnitTier;                 // +0x24
    bool m_bAllowRerolls;                   // +0x28
    bool m_bCareAboutDupes;                 // +0x29
    int32_t m_nMaxTierForLevel3;            // +0x2c
    int32_t m_nMaxToTakeToLevel3;           // +0x30
    bool m_bIsPersonality;                  // +0x34
    CUtlVector<const char*> m_vecNames;     // +0x38
    CUtlVector<uint8_t> m_vecUnderlords;    // +0x50
    CUtlVector<int32_t> m_vecPersonalities; // +0x68
    KeyValues3* m_pKeyValues;               // +0x80
};
static_assert(offsetof(DAC_BotData_t, m_nMaxLevelToBuy) == 0x20, "DAC_BotData_t::m_nMaxLevelToBuy");
static_assert(offsetof(DAC_BotData_t, m_vecNames) == 0x38, "DAC_BotData_t::m_vecNames");
static_assert(offsetof(DAC_BotData_t, m_pKeyValues) == 0x80, "DAC_BotData_t::m_pKeyValues");
static_assert(sizeof(DAC_BotData_t) == 0x88, "DAC_BotData_t size");

struct DAC_BotDifficulty_t : public IDACGameDefinition {
    int32_t m_nID;                   // +0x08
    const char* m_pszName;           // +0x10
    CUtlVector<int32_t> m_vecBots;   // +0x18
    CUtlVector<int32_t> m_vecBotsPB; // +0x30
    KeyValues3* m_pKeyValues;        // +0x48
};
static_assert(offsetof(DAC_BotDifficulty_t, m_pKeyValues) == 0x48, "DAC_BotDifficulty_t::m_pKeyValues");
static_assert(sizeof(DAC_BotDifficulty_t) == 0x50, "DAC_BotDifficulty_t size"); // allocated with 0x50 bytes at host.dll:0x1ca8d6

#endif // SOURCE2_DAC_BOT_DATA_H
