#pragma once
// src: RTTI (.?AVCDAC_Item_DivineRapier@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Item_DivineRapier 0x5d8 [0 fields], base CDAC_Item 0x578);
//      str ("attack_damage", "defensive_unstoppable_duration", "bonus_damage");
//      reads dac_item_dtors.h and server_entities.h read-only.
// Standalone Source 2 server CDAC_Item_DivineRapier header.

#include <stddef.h>
#include <stdint.h>

#include "dac_item_dtors.h"

class KeyValues;

void Server_KVSetInt(KeyValues* pKV, const char* pszKey, int32_t nVal);     // src: server.dll:0xbe8010
void Server_KVSetFloat(KeyValues* pKV, const char* pszKey, float flVal);    // src: server.dll:0xbe7f40

struct CDACRapierBuddyEntry {
    uint64_t m_nBuddyId;
    uint64_t m_nBuddyMeta;
    uint64_t m_nBuddyFlags;
};
static_assert(sizeof(CDACRapierBuddyEntry) == 0x18, "CDACRapierBuddyEntry size");

struct CDACRapierShopSlot {
    int32_t m_nUnitID;
    int32_t m_nShopFlags;
    uint64_t m_nCost;
    uint64_t m_nKeywordMask;
    uint64_t m_nTierMeta;
    uint64_t m_nReserved20;
};
static_assert(sizeof(CDACRapierShopSlot) == 0x28, "CDACRapierShopSlot size");

// Mirrors schema server.dll.json CDACPlayerState prefix up to +0x334 (combat rapier stack counter).
struct CDACRapierBoardState {
    uint32_t m_unPlayerSlot;                   // +0x000
    uint32_t m_eLobbyTeam;                     // +0x004
    CDACRapierBuddyEntry m_BoardBuddy0;        // +0x008..+0x020
    CDACRapierBuddyEntry m_BoardBuddy1;        // +0x020..+0x038
    CDACRapierBuddyEntry m_BoardBuddy2;        // +0x038..+0x050
    uint64_t m_nBoardBuddyStateTail;           // +0x050
    int32_t m_nGold;                           // +0x058
    bool m_bShopLocked;                        // +0x05c
    bool m_bBoughtTurboBucketThisGame;         // +0x05d
    bool m_bUsedTurboBucketReroll;             // +0x05e
    bool m_bUsedItemRerollThisRound;           // +0x05f
    float m_flBrawnyKills;                     // +0x060
    float m_flBrawnyKillsQueued;               // +0x064
    bool m_bPlayerAbandoned;                   // +0x068
    bool m_bKickedForDisconnection;            // +0x069
    uint16_t m_bFreeFirstReroll;               // +0x06a
    int32_t m_nRerollCost;                     // +0x06c
    CUtlVectorRaw m_vecUnits;                  // +0x070..+0x088
    CDACRapierShopSlot m_ShopSlot0;            // +0x088..+0x0b0
    CDACRapierShopSlot m_ShopSlot1;            // +0x0b0..+0x0d8
    CDACRapierShopSlot m_ShopSlot2;            // +0x0d8..+0x100
    CDACRapierShopSlot m_ShopSlot3;            // +0x100..+0x128
    CDACRapierShopSlot m_ShopSlot4;            // +0x128..+0x150
    uint64_t m_nShopUnitsTail;                 // +0x150
    CUtlVectorRaw m_vecTurboBucket0;           // +0x158..+0x170
    CUtlVectorRaw m_vecTurboBucket1;           // +0x170..+0x188
    CUtlVectorRaw m_vecTurboBucket2;           // +0x188..+0x1a0
    CUtlVectorRaw m_vecTurboBucket3;           // +0x1a0..+0x1b8
    CUtlVectorRaw m_vecTurboBucket4;           // +0x1b8..+0x1d0
    uint64_t m_nTurboBucketMeta0;              // +0x1d0
    uint64_t m_nTurboBucketMeta1;              // +0x1d8
    int32_t m_nPartyIndex;                     // +0x1e0
    int32_t m_nDevNextCombatTakeDamage;        // +0x1e4
    uint64_t m_bHumanPlayer;                   // +0x1e8
    void* m_pPlayerBot;                        // +0x1f0
    uint32_t m_bIgnoreUnitCombinesOnBoard;     // +0x1f8
    int32_t m_nUnitLimitBonus;                 // +0x1fc
    int32_t m_nShopCostDelta;                  // +0x200
    uint32_t m_unGoldSpentInRerollsThisRound;  // +0x204
    uint32_t m_unGoldSpentInLevelsThisRound;   // +0x208
    uint32_t m_unGoldSpentInUnitsThisRound;    // +0x20c
    uint32_t m_unRerollsThisRound;             // +0x210
    uint32_t m_unDamageToUnitsThisRound;       // +0x214
    uint32_t m_unDamageToPlayersThisRound;     // +0x218
    uint32_t m_unShopGenerationID;             // +0x21c
    CUtlVectorRaw m_vecItemChoiceRewards;      // +0x220..+0x238
    CUtlVectorRaw m_vecCurrentRewardTiers;     // +0x238..+0x250
    CUtlVectorRaw m_vecTalentsAvailable;       // +0x250..+0x268
    CUtlVectorRaw m_vecTalentsSelected;        // +0x268..+0x280
    CUtlVectorRaw m_vecTalents;                // +0x280..+0x298
    uint64_t m_unUnderlordBuildId;             // +0x298
    CUtlRBTreeRaw m_mapWinLossRecord;          // +0x2a0..+0x2c8
    CUtlRBTreeRaw m_mapSynergyCounts;          // +0x2c8..+0x2f0
    CUtlVectorRaw m_vecBoardItems;             // +0x2f0..+0x308
    CUtlVectorRaw m_vecCombatEvents;           // +0x308..+0x320
    uint64_t m_nCombatRoundSeed;               // +0x320
    uint64_t m_nCombatMeta328;                 // +0x328
    int32_t m_nCombatFlags330;                 // +0x330
    int32_t m_nRapierStacks;                   // +0x334
};
static_assert(offsetof(CDACRapierBoardState, m_nGold) == 0x58, "CDACRapierBoardState::m_nGold");
static_assert(offsetof(CDACRapierBoardState, m_pPlayerBot) == 0x1f0, "CDACRapierBoardState::m_pPlayerBot");
static_assert(offsetof(CDACRapierBoardState, m_unUnderlordBuildId) == 0x298, "CDACRapierBoardState::m_unUnderlordBuildId");
static_assert(offsetof(CDACRapierBoardState, m_nRapierStacks) == 0x334, "CDACRapierBoardState::m_nRapierStacks");

// Mirrors schema server.dll.json CDACUnitState (sizeof 0x50, 19 fields).
struct CDACRapierPlayerOwner {
    int32_t m_nEntIndex;                       // +0x00
    int32_t m_nPositionX;                      // +0x04 (m_Position.x)
    int32_t m_nPositionY;                      // +0x08 (m_Position.y)
    int32_t m_nRank;                           // +0x0c
    float m_flHealth;                          // +0x10
    float m_flMana;                            // +0x14
    int32_t m_nUnitsConsumed;                  // +0x18
    int32_t m_nGoldConsumed;                   // +0x1c
    float m_flKills;                           // +0x20
    uint32_t m_unKillStreak;                   // +0x24
    uint32_t m_unDuelBonusDamage;              // +0x28
    int32_t m_nUnitCapCost;                    // +0x2c
    bool m_bIsPlaceableItem;                   // +0x30
    bool m_bBotIgnore;                         // +0x31
    bool m_bCanMoveToBench;                    // +0x32
    bool m_bCanBeSold;                         // +0x33
    float m_flScoreForAutoPosition;            // +0x34
    uint32_t m_bRecommendedForPlacement;       // +0x38
    float m_flTimePlaced;                      // +0x3c
    void* m_pUnitDef;                          // +0x40
    CDACRapierBoardState* m_pBoard;            // +0x48
};
static_assert(offsetof(CDACRapierPlayerOwner, m_pBoard) == 0x48, "CDACRapierPlayerOwner::m_pBoard");
static_assert(sizeof(CDACRapierPlayerOwner) == 0x50, "CDACRapierPlayerOwner size");

class CDACRapierOwnerNPC : public CBaseEntity {
public:
    void* m_pModifierManager;           // +0x440
    uint64_t m_nField448;               // +0x448
    uint64_t m_nUnitState64;            // +0x450
    uint64_t m_nField458;               // +0x458
    CDACRapierPlayerOwner* m_pPlayer;   // +0x460
};
static_assert(offsetof(CDACRapierOwnerNPC, m_pPlayer) == 0x460, "CDACRapierOwnerNPC::m_pPlayer");

// ---- CDAC_Item_DivineRapier (schema server.dll.json: sizeof 0x5d8, 0 fields, base CDAC_Item 0x578) ----
class CDAC_Item_DivineRapier : public CDAC_Item {
public:

    void PopulateIntrinsicModifierKV(KeyValues* pKV); // server.dll:0x25c7a0 (439 B)

    // Lists read by Spawn (server.dll:0x25c580) and named after the keys
    CUtlVector<int32_t> m_vecAttackDamage;                // +0x578
    CUtlVector<int32_t> m_vecOffensiveBonusDamage;        // +0x590
    CUtlVector<float> m_vecDefensiveUnstoppableDuration;  // +0x5a8
    CUtlVector<int32_t> m_vecSupportBonusDamagePerWin;    // +0x5c0
};
static_assert(offsetof(CDAC_Item_DivineRapier, m_vecAttackDamage) == 0x578, "CDAC_Item_DivineRapier::m_vecAttackDamage");
static_assert(sizeof(CDAC_Item_DivineRapier) == 0x5d8, "CDAC_Item_DivineRapier size");
