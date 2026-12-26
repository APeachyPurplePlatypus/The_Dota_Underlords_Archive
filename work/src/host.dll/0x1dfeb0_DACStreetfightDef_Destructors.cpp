// src: deleting destructors of two IDACGameDefinition records
//   DACStreetfightDef     host.dll:0x1dfeb0 (259 B, vtable 0x33cbf8), allocated (0x78 bytes) at 0x1c9cbb, loader 0x1b92c0
//   DAC_BotDifficulty_t   host.dll:0x1de680 (244 B, vtable 0x33cc98), allocated (0x50 bytes) at 0x1ca8d6, loader 0x1ba110
// Class names from RTTI; member names are the KV3 key names the loaders read into them, in Valve member style.

#include "../../include/source2/dac_definitions.h"

inline IDACGameDefinition::~IDACGameDefinition() {
}

// One entry of the "rounds" array (32 bytes, filled at host.dll:0x1b962a..0x1b96d9). guess: name
struct DACStreetfightRound_t {
    int32_t m_nRound;           // +0x00 key "round"
    const char* m_pszBoardCode; // +0x08 key "board_code"
    int32_t m_nLevel;           // +0x10 key "level"
    int32_t m_nPlayerGold;      // +0x14 key "player_gold"
    int32_t m_nBotGold;         // +0x18 key "bot_gold"
};
static_assert(sizeof(DACStreetfightRound_t) == 0x20, "DACStreetfightRound_t");

struct DACStreetfightDef : public IDACGameDefinition {
    const char* m_pszName;                         // +0x08 guess: name; the definition's own key name (0x1b9301)
    CUtlString m_strVo;                            // +0x10 key "vo"
    KeyValues3* m_pKeyValues;                      // +0x18 guess: name; the loader's KV3 argument
    int32_t m_nID;                                 // +0x20 key hash 0x18be5e5f "id"
    bool m_bUnderlord;                             // +0x24 key "underlord"
    int32_t m_nBotPersonality;                     // +0x28 key "bot_personality"
    bool m_bBotBuyingDisabled;                     // +0x2c key "bot_buying_disabled"
    int32_t m_nHealth;                             // +0x30 key "health"
    int32_t m_nDifficulty;                         // +0x34 key "difficulty"
    bool m_bBotIgnoreNeutrals;                     // +0x38 key "bot_ignore_neutrals"
    bool m_bBotIgnoreUnits;                        // +0x39 key "bot_ignore_units"
    bool m_bNeutralsCountForCap;                   // +0x3a key "neutrals_count_for_cap"
    bool m_bIgnoreCap;                             // +0x3b key "ignore_cap"
    bool m_bIsWeekly;                              // +0x3c key "is_weekly"
    int32_t m_nPlayerBrawnyKills;                  // +0x40 key "player_brawny_kills"
    int32_t m_nBotBrawnyKills;                     // +0x44 key "bot_brawny_kills"
    CUtlVector<DACStreetfightRound_t> m_vecRounds; // +0x48 key "rounds"
    CUtlVector<const char*> m_vecBotItems;         // +0x60 key "bot_items" (8-byte elements, plain store at 0x1b9800)
};
static_assert(sizeof(DACStreetfightDef) == 0x78, "DACStreetfightDef");

struct DAC_BotDifficulty_t : public IDACGameDefinition {
    int32_t m_nID = -1;                // +0x08 guess: name; -1 in the constructor (0x1ca8f5)
    const char* m_pszName = "UNKNOWN"; // +0x10 guess: name; the definition's own key name (0x1ba127)
    CUtlVector<int32_t> m_vecBots;     // +0x18 key "bots"
    CUtlVector<int32_t> m_vecBotsPB;   // +0x30 key "botsPB"
    KeyValues3* m_pKeyValues;          // +0x48 guess: name; the loader's KV3 argument (0x1ba15b)
};
static_assert(sizeof(DAC_BotDifficulty_t) == 0x50, "DAC_BotDifficulty_t");

DACStreetfightDef* CreateStreetfightDef() { // guess: name; host.dll creates the record inside the definition file loader
    return new DACStreetfightDef;
}

DAC_BotDifficulty_t* CreateBotDifficulty() { // guess: name; as above
    return new DAC_BotDifficulty_t;
}
