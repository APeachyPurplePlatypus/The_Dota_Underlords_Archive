#pragma once
// src: RTTI (.?AVCDAC_PB_Bot2@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_PB_Bot2 0x2a8 [58 fields], base IDACPlayerBot 0x10);
//      imp (tier0.dll!g_pMemAlloc);
//      reads tier0_memalloc.h and tier1_containers.h read-only.
// Standalone Source 2 server CDAC_PB_Bot2 header (zero ODR with legacy IDACPlayerBot).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"
#include "tier1_containers.h"
#include "dac_player_slot.h" // PlayerSlot_t
#include "dac_shareddefs.h" // UnderlordID_t
#include "dac_unit_state.h" // CDACUnitState, DACUnitDef, DACBoardPosition_t
#include "tier1/utlhashmap.h"
#include "tier1/utlpair.h"

enum EUnitKeyword : int; // protobuf enum of dac_gamemessages.proto
struct BoardScores_t; // dac_bot_board_scores.h
struct DACItemDef;    // dac_definitions.h

// A unit offered in the shop of the bot's player. guess: names
struct DACBotShopUnit_t {
    int32_t m_nShopIndex;         // +0x00
    const DACUnitDef* m_pUnitDef; // +0x08
};
static_assert(sizeof(DACBotShopUnit_t) == 0x10, "DACBotShopUnit_t size");

namespace DACPlayerBot {

class CDACPlayerBotBase {
public:
    virtual ~CDACPlayerBotBase();
    int32_t m_nDifficulty; // +0x08 guess: name; server.dll:0x2e3de2 gives the bot free rerolls and gold at 6
};
static_assert(sizeof(CDACPlayerBotBase) == 0x10, "CDACPlayerBotBase size");

} // namespace DACPlayerBot

// ---- CDAC_PB_Bot2 (schema server.dll.json: sizeof 0x2a8, 58 fields, base IDACPlayerBot) ----
class CDAC_PB_Bot2 : public DACPlayerBot::CDACPlayerBotBase {
public:
    // src: RTTI CDAC_PB_Bot2 vtable (server.dll:0xdf78e8, 17 slots; slot 0 is inherited base destructor/binding)
    virtual void DestroyBot();                                                       // slot 1 (+0x08): server.dll:0x2eb910; guess: name
    virtual void SaveBotState();                                                     // slot 2 (+0x10): server.dll:0x2eda00; guess: name
    virtual void InitBot();                                                          // slot 3 (+0x18): server.dll:0x2dec60; guess: name
    virtual void ResetBot();                                                         // slot 4 (+0x20): server.dll:0x29dfe0; guess: name
    virtual void OnBotConnected();                                                   // slot 5 (+0x28): server.dll:0x2de9d0; guess: name
    virtual void OnBotDisconnected();                                                // slot 6 (+0x30): noop; guess: name
    virtual void OnGameStateChanged(int eGameState, int eRoundPhase, int nRoundNumber); // slot 7 (+0x38): server.dll:0x2e0ea0 (646 B); guess: name

    bool DoRoundActions(); // server.dll:0x2ea4a0; guess: name (called in prepare-phase loop)
    void ClearBoardCache(); // server.dll:0x2e0df0 (92 B)
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0x2eb920 (8409 B). guess: name
    // guess: names, from what the functions do with the schema members.
    int32_t CollectAffordableShopUnits(CUtlVector<DACBotShopUnit_t>& vecAffordable); // server.dll:0x2e61f0; returns the best power level
    void PositionKnights();                                                          // server.dll:0x2e6d60
    void PositionKnightsAroundMelee(CUtlVector<CDACUnitState*>& vecMelee, CUtlVector<CDACUnitState*>& vecRanged); // server.dll:0x2e6580
    void PositionRangedKnights();                                                    // server.dll:0x2e6a10
    void AddBoardNoise(BoardScores_t& scores);                                       // server.dll:0x2e14a0
    // The cells of the board in the order the bot tries them for a unit of this kind.
    const CUtlVector<DACBoardPosition_t>& GetBoardPriority(const DACUnitDef* pUnitDef); // server.dll:0x2e15b0
    // The next ones are the shop part of a round. guess: names
    bool BuyUnits(const CUtlVector<CDACUnitState*>& vecUnits);                       // server.dll:0x2e3e70
    bool BuyFromTurboShop();                                                         // server.dll:0x2e4720
    bool BuyBestShopUnit(const CUtlVector<DACBotShopUnit_t>& vecUnits, CUtlVector<DACBotShopUnit_t>& vecRejected,
                         int& nFirst, int& nSecond);                                 // server.dll:0x2e42e0
    bool SellForBetterUnit(const CUtlVector<CDACUnitState*>& vecUnits, int nFirst, int nSecond); // server.dll:0x2e7f80
    void BuyMostWantedUnit(const CUtlVector<DACBotShopUnit_t>& vecUnits);            // server.dll:0x2e85b0
    bool BuyRejectedUnit(CUtlVector<DACBotShopUnit_t>& vecRejected, const CUtlVector<DACBotShopUnit_t>& vecUnits); // server.dll:0x2e8b90
    bool IsWantedByTeammate(const CDACPlayerState* pPlayer, int nUnitID);            // server.dll:0x2eb270
    bool AddsKeywordOf(const DACUnitDef* pUnitDef, const CUtlVector<EUnitKeyword>& vecKeywords); // server.dll:0x2df990
    void BuyRandomUnit(CUtlVector<DACBotShopUnit_t> vecUnits);                       // server.dll:0x2e8780
    bool IsWantedUnit(const DACUnitDef* pUnitDef);                                   // expanded in server.dll:0x2e8780
    void NoteGoingToLevel3(int nUnitID);                                             // expanded in server.dll:0x2e8780
    bool RerollIfUseful();                                                           // server.dll:0x2e3af0
    bool IsAuraUnit(const CDACUnitState* pUnit);                                     // server.dll:0x2eab20
    // Gives an item of the player to the first unit that can use it and has none yet; the unit joins the list.
    bool GiveItemToFirstFittingUnit(const CUtlVector<CDACUnitState*>& vecUnits, CUtlVector<CDACUnitState*>& vecEquipped,
                                    bool bMeleeItemsToMelee, int nItemSlot, const DACItemDef* pItemDef);  // server.dll:0x2e2440

    PlayerSlot_t m_unPlayerSlot;                          // +0x10
    CUtlString m_strPersonaName;                          // +0x18
    bool m_bCanAdjustPersonality;                         // +0x20
    bool m_bAllowBuySell;                                 // +0x21
    bool m_bAllowUnderlord;                               // +0x22
    int32_t m_nRoundNumber;                               // +0x24
    int32_t m_nLastPersonalityConsideredRound;            // +0x28
    float m_flBoardNoiseMagnitude;                        // +0x2c
    float m_flBoardHorizontalPreference;                  // +0x30
    float m_flBoardVerticalPreference;                    // +0x34
    CUtlVector<DACBoardPosition_t> m_vecBoardPriority_Melee;               // +0x38
    CUtlVector<DACBoardPosition_t> m_vecBoardPriority_Ranged;              // +0x50
    CUtlVector<DACBoardPosition_t> m_vecBoardPriority_Assassin;            // +0x68
    CUtlHashMap<int32_t, int32_t> m_mapUnitCounts;        // +0x80 guess: name (not in the schema); unit id -> number of units; its Find is server.dll:0x374f80
    CUtlVector<CDACUnitState*> m_vecKnights;              // +0xd8
    bool m_bUnitKeywords[56];                             // +0xf0..+0x128
    int32_t m_nLowestPowerLevel;                          // +0x128
    int32_t m_nPowerLevelTotal;                           // +0x12c
    int32_t m_nBoardUnits;                                // +0x130
    int32_t m_nBenchUnits;                                // +0x134
    int32_t m_nFallbacksDesired;                          // +0x138
    int32_t m_nMaxUnitCapToBuyFor;                        // +0x13c
    bool m_bSetBoardOccupied[8][4];                       // +0x140
    CDACUnitState* m_pLowestPLUnit;                       // +0x160
    CUtlVector<int32_t> m_vecBoardUnits;                  // +0x168
    CUtlVector<int32_t> m_vecBenchUnits;                  // +0x180
    CUtlVector<int32_t> m_vecGoingToL3;                   // +0x198
    bool m_bNeedsReposition;                              // +0x1b0
    bool m_bNeedsItemAssign;                              // +0x1b1
    bool m_bNeedsUnitRemap;                               // +0x1b2
    bool m_bAllowCombines;                                // +0x1b3
    bool m_bAllowLevel3;                                  // +0x1b4
    bool m_bFollowBoughtSynergies;                        // +0x1b5
    bool m_bSellOld;                                      // +0x1b6
    bool m_bKeepCombineds;                                // +0x1b7
    int32_t m_nMaxLevelToBuy;                             // +0x1b8
    int32_t m_nMaxTier;                                   // +0x1bc
    bool m_bAllowRerolls;                                 // +0x1c0
    bool m_bCareAboutDupes;                               // +0x1c1
    bool m_bPersonality;                                  // +0x1c2
    int32_t m_nMaxTierForLevel3;                          // +0x1c4
    int32_t m_nMaxGoingToLevel3;                          // +0x1c8
    UnderlordID_t m_unUnderlord;                          // +0x1cc
    CUtlVector<EUnitKeyword> m_vecKeywords;               // +0x1d0
    CUtlVector<int32_t> m_vecUnitIDs;                     // +0x1e8
    CUtlVector<CUtlString> m_vecTalents;                  // +0x200
    int32_t m_nPersonality;                               // +0x218
    CUtlVector<CUtlPair<uint32_t, float> > m_vecItemOffsets;// +0x220 guess: the pair (saved as an array of an unsigned number and a float)
    int32_t m_nUnitsBoughtThisRound;                      // +0x238
    int32_t m_nUnitsCombinedThisRound;                    // +0x23c
    int32_t m_nRoundsSinceBoughtUnit;                     // +0x240
    bool m_bSentGG;                                       // +0x244
    int32_t m_nLastHealth;                                // +0x248
    bool m_bSentDuosRequest;                              // +0x24c
    CUtlVector<int32_t> m_vecTeammateRequestedUnits;      // +0x250
    CUtlVector<int32_t> m_vecOurRequestedUnits;           // +0x268
    CUtlVector<EUnitKeyword> m_vecTeammateRequestedKeywords;// +0x280
    double m_flLastThanks;                                // +0x298
    int32_t m_nCheatCounter;                              // +0x2a0
};
static_assert(offsetof(CDAC_PB_Bot2, m_unPlayerSlot) == 0x10, "CDAC_PB_Bot2::m_unPlayerSlot");
static_assert(offsetof(CDAC_PB_Bot2, m_mapUnitCounts) == 0x80, "CDAC_PB_Bot2::m_mapUnitCounts");
static_assert(offsetof(CDAC_PB_Bot2, m_vecKnights) == 0xd8, "CDAC_PB_Bot2::m_vecKnights");
static_assert(offsetof(CDAC_PB_Bot2, m_pLowestPLUnit) == 0x160, "CDAC_PB_Bot2::m_pLowestPLUnit");
static_assert(offsetof(CDAC_PB_Bot2, m_bNeedsReposition) == 0x1b0, "CDAC_PB_Bot2::m_bNeedsReposition");
static_assert(offsetof(CDAC_PB_Bot2, m_bNeedsItemAssign) == 0x1b1, "CDAC_PB_Bot2::m_bNeedsItemAssign");
static_assert(offsetof(CDAC_PB_Bot2, m_bNeedsUnitRemap) == 0x1b2, "CDAC_PB_Bot2::m_bNeedsUnitRemap");
static_assert(offsetof(CDAC_PB_Bot2, m_flLastThanks) == 0x298, "CDAC_PB_Bot2::m_flLastThanks");
static_assert(offsetof(CDAC_PB_Bot2, m_nCheatCounter) == 0x2a0, "CDAC_PB_Bot2::m_nCheatCounter");
static_assert(sizeof(CDAC_PB_Bot2) == 0x2a8, "CDAC_PB_Bot2 size");
