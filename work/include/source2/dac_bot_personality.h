#pragma once
// DAC_BotPersonality_t, one entry of bots_personalities.vdacdefs.
// src: RTTI .?AUDAC_BotPersonality_t@@ : IDACGameDefinition (host.dll vtable 0x33cc48, sizeof 0xf8);
//      constructor inlined in host.dll:0x1dd0a0, destructor host.dll:0x1de7c0, loader host.dll:0x1ba470,
//      server consumers server.dll:0x2dfaf0 and 0x2dfd00.
#include <stddef.h>
#include <stdint.h>

#include "dac_definitions.h"
#include "tier1/utlhashtable.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct DAC_BotPersonality_t : public IDACGameDefinition {
    int32_t m_nID;                             // +0x08 key "id" (default -1)
    int32_t m_nPersonalityGroup;               // +0x0c key "personalityGroup" (default -1)
    const char* m_pszName;                     // +0x10 (default "UNKNOWN")
    bool m_bIsStub;                            // +0x18 key "isStub" (default false)
    bool m_bIsStreetfight;                     // +0x19 key "isStreetfight" (default false)
    CUtlVector<uint8_t> m_vecUnderlords;       // +0x20 key "underlords"
    bool m_bSellObsolete;                      // +0x38 key "sellObsolete" (default false)
    int32_t m_nMaxLevelToBuy;                  // +0x3c key "maxLevelToBuy" (default -1)
    int32_t m_nMaxTierForLevel3;               // +0x40 key "maxTierForLevel3" (default 3)
    CUtlVector<const DACUnitDef*> m_vecUnits;  // +0x48 guess: name
    CUtlVector<int32_t> m_vecKeywords;         // +0x60 key "keywords"
    CUtlVector<int32_t> m_vecTalents;          // +0x78
    CUtlVector<const char*> m_vecNames;        // +0x90 key "names"
    CUtlHashtable<int32_t, int32_t> m_mapSynergyWeights; // +0xa8 (0x20 B)
    CUtlHashtable<int32_t, int32_t> m_mapUnitWeights;    // +0xc8 (0x20 B)
    CUtlString m_strDescription;               // +0xe8
    KeyValues3* m_pKVData;                     // +0xf0 (default nullptr)

    DAC_BotPersonality_t()
        : m_nID(-1),
          m_nPersonalityGroup(-1),
          m_pszName("UNKNOWN"),
          m_bIsStub(false),
          m_bIsStreetfight(false),
          m_bSellObsolete(false),
          m_nMaxLevelToBuy(-1),
          m_nMaxTierForLevel3(3),
          m_pKVData(nullptr) {}

    void RebindReferences(); // src: host.dll:0x1bab50 (called by CDACGameManager::ActivateDefinitionSet host.dll:0x1c39c0); guess: name
};
static_assert(offsetof(DAC_BotPersonality_t, m_nMaxLevelToBuy) == 0x3c, "DAC_BotPersonality_t::m_nMaxLevelToBuy");
static_assert(offsetof(DAC_BotPersonality_t, m_vecUnits) == 0x48, "DAC_BotPersonality_t::m_vecUnits");
static_assert(offsetof(DAC_BotPersonality_t, m_vecKeywords) == 0x60, "DAC_BotPersonality_t::m_vecKeywords");
static_assert(offsetof(DAC_BotPersonality_t, m_mapSynergyWeights) == 0xa8, "DAC_BotPersonality_t::m_mapSynergyWeights");
static_assert(offsetof(DAC_BotPersonality_t, m_mapUnitWeights) == 0xc8, "DAC_BotPersonality_t::m_mapUnitWeights");
static_assert(offsetof(DAC_BotPersonality_t, m_strDescription) == 0xe8, "DAC_BotPersonality_t::m_strDescription");
static_assert(sizeof(DAC_BotPersonality_t) == 0xf8, "DAC_BotPersonality_t size");
