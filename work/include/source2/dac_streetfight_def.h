#pragma once
// CDACStreetfightDef, one entry of streetfights.vdacdefs (moved out of server_gamemodes.h so host.dll can include it).
// src: RTTI .?AUDACStreetfightDef@@ : IDACGameDefinition (host.dll vtable 0x33cbf8, sizeof 0x78);
//      loader host.dll:0x1b92c0 (1391 B), destructor host.dll:0x1dfeb0 (259 B),
//      server consumer server.dll:0x1d8eb0 (CDAC_GM_Streetfight).
#include <stddef.h>
#include <stdint.h>

#include "dac_definitions.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct KeyValues3;
class CInitializeUtils;

struct DACStreetfightRound {
    int m_nRound;                         // +0x00 key "round"
    const char* m_pszBoardCode = nullptr; // +0x08 key "board_code"
    int m_nLevel;                         // +0x10 key "level"
    int m_nPlayerGold;                    // +0x14 key "player_gold"
    int m_nBotGold;                       // +0x18 key "bot_gold"

    // src: host.dll:0x1b92c0 (ODL L0314: default-init + ctor reset of m_pszBoardCode preserves SIB order [rcx+rax+8])
    DACStreetfightRound() { m_pszBoardCode = nullptr; }
};
static_assert(sizeof(DACStreetfightRound) == 0x20, "Streetfight round stride");

struct CDACStreetfightDef : public IDACGameDefinition {
    const char* m_pszName;                       // +0x08 from CInitializeUtils slot 0
    CUtlString m_strVO;                          // +0x10 key "vo"
    KeyValues3* m_pKV;                           // +0x18 loader KV3 argument
    uint32_t m_unID;                             // +0x20 key "id"
    uint8_t m_unUnderlord;                       // +0x24 key "underlord"
    int m_nBotPersonality;                       // +0x28 key "bot_personality"
    bool m_bBotBuyingDisabled;                   // +0x2c key "bot_buying_disabled"
    int m_nHealth;                               // +0x30 key "health"
    int m_nDifficulty;                           // +0x34 key "difficulty"
    bool m_bBotIgnoreNeutrals;                   // +0x38 key "bot_ignore_neutrals"
    bool m_bBotIgnoreUnits;                      // +0x39 key "bot_ignore_units"
    bool m_bNeutralsCountForCap;                 // +0x3a key "neutrals_count_for_cap"
    bool m_bIgnoreCap;                           // +0x3b key "ignore_cap"
    bool m_bIgnorePrestige;                      // +0x3c loader key "is_weekly"
    int m_nPlayerBrawnyKills;                    // +0x40 key "player_brawny_kills"
    int m_nBotBrawnyKills;                       // +0x44 key "bot_brawny_kills"
    CUtlVector<DACStreetfightRound> m_vecRounds; // +0x48 key "rounds"
    CUtlVector<const char*> m_vecBotItems;       // +0x60 key "bot_items"

    bool InitFromKeyValues(KeyValues3* pKV, CInitializeUtils* pUtils); // src: host.dll:0x1b92c0 (1391 B)
};
static_assert(offsetof(CDACStreetfightDef, m_unID) == 0x20, "CDACStreetfightDef::m_unID");
static_assert(offsetof(CDACStreetfightDef, m_unUnderlord) == 0x24, "CDACStreetfightDef::m_unUnderlord");
static_assert(offsetof(CDACStreetfightDef, m_bIgnorePrestige) == 0x3c, "CDACStreetfightDef::m_bIgnorePrestige");
static_assert(offsetof(CDACStreetfightDef, m_vecRounds) == 0x48, "Streetfight rounds");
static_assert(offsetof(CDACStreetfightDef, m_vecBotItems) == 0x60, "Streetfight bot items");
static_assert(sizeof(CDACStreetfightDef) == 0x78, "CDACStreetfightDef size");
