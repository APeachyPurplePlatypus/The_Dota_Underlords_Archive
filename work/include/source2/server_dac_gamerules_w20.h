#pragma once
// src: RTTI (.?AVCDACGameRules@@ in server.dll, COL off=0x0);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDACGameRules header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

#include "server_gamemodes.h" // CDACGameMode, CDACPlayerState, PlayerSlot_t
#include "tier1/utlmap.h"

class CMsgCombatEvent;
class CMsgRoundCombat; // generated protobuf message (work/protos/gen/dac_gamemessages.pb.h)

class IDACSubSystemReset {
public:
    virtual void Ds0(); virtual void Ds1(); virtual void Ds2(); virtual void Ds3();
    virtual void Ds4(); virtual void Ds5(); virtual void Ds6(); virtual void Ds7();
    virtual void Ds8(); virtual void Ds9(); virtual void Ds10(); virtual void Ds11();
    virtual void Ds12(); virtual void Ds13(); virtual void Ds14(); virtual void Ds15();
    virtual void Ds16(); virtual void Ds17(); virtual void Ds18(); virtual void Ds19();
    virtual void Ds20(); virtual void Ds21(); virtual void Ds22(); virtual void Ds23();
    virtual void Ds24(); virtual void Ds25(); virtual void Ds26(); virtual void Ds27();
    virtual void Ds28(); virtual void Ds29(); virtual void Ds30(); virtual void Ds31();
    virtual void Reset(); // slot 32 (+0x100)
};

struct CDACPlayerSlotEntry {
    uint8_t m_OpaqueSlotPrefix[0x348]; // +0x000..+0x348 // RULE-EXCEPTION: filler-member, opaque non-schema CDACPlayerSlot prefix before m_pBoardHandle (+0x348)
    void* m_pBoardHandle;              // +0x348
};
static_assert(offsetof(CDACPlayerSlotEntry, m_pBoardHandle) == 0x348, "CDACPlayerSlotEntry::m_pBoardHandle");

// guess: names; server.dll:0x1b5d30 reads the tier of the item and stores the slot of the chosen player
struct DACItemAssignment_t {
    const DACItemDef* m_pItemDef; // +0x00
    PlayerSlot_t m_unPlayerSlot;  // +0x08
};
static_assert(sizeof(DACItemAssignment_t) == 0x10, "DACItemAssignment_t size");

class CDACGameRules : public CMultiplayRules {
public:
    bool Damage_NoPhysicsForce(int iDmgType) override;     // slot 25, server.dll:0x94ae20 (33 B)
    float FlPlayerFallDamage(CBasePlayer* pPlayer) override; // slot 67, server.dll:0x94b320 (96 B)
    bool AddSpectator(uint32_t unAccountID); // server.dll:0x1aa630 (739 B) guess: name; assigns a free spectator slot to unAccountID
    PlayerSlot_t GetPlayerSlotForAccountID(uint32_t unAccountID) const // guess: name; inlined in AddSpectator (0x1aa630)
    {
        for (CDACPlayerState* pPlayer : m_vecPlayerStates) {
            if (pPlayer->m_unAccountID == unAccountID)
                return pPlayer->m_unPlayerSlot;
        }
        int nIdx = m_mapAccountIDToSpectatorSlot.FindKey(unAccountID);
        return nIdx != m_mapAccountIDToSpectatorSlot.InvalidIndex()
            ? m_mapAccountIDToSpectatorSlot[nIdx]
            : PlayerSlot_t{0};
    }
    void RemoveSpectator(uint32_t unAccountID); // server.dll:0x1aaaa0 (545 B) guess: name; removes spectator account ID, clears target, recycles slot
    void SetSpectatorTarget(PlayerSlot_t unSpectatorSlot, PlayerSlot_t unTargetSlot); // server.dll:0x1c5aa0 (291 B) guess: name; called by RemoveSpectator (0x1aab90)
    void ClearBoardsAndMatchState(); // server.dll:0x1ce9e0 (109 B)
    // server.dll:0x1cb830 (538 B): the odds of the five item tiers for the player. guess: name
    const CUtlVectorFixed<int32_t, 5>& GetItemTierOdds(int32_t nRoundConfig, const CDACPlayerState* pPlayer);
    void AssignItemsToPlayers(); // server.dll:0x1b5d30 (769 B) guess: name
    // guess: names. A player buys a unit of the shop; the generation id rejects a request that was made for an older shop.
    void BuyUnit(PlayerSlot_t slot, int nShopIndex, uint32_t unShopGenerationID, DACBoardPosition_t position); // server.dll:0x1c4660
    // guess: names. A random item of the tier, or of the next lower tier that has one. Every item that was not offered before, or
    // is not global, counts three times. Nothing reads the last parameter; only the recursive call passes it.
    const DACItemDef* PickRandomItem(int32_t nTier, const CUtlVector<const DACItemDef*>& vecExcluded,
                                     const CUtlVector<const DACItemDef*>& vecOffered, bool bEquipmentOnly, int32_t nUnused = -1); // server.dll:0x1cb440
    // guess: names. The player's state as fetched for modification: every caller that goes on to change the state
    // runs this loop over m_vecPlayerStates and bumps CDACPlayerState::m_nChangeNumber of the state it finds
    // (server.dll 0x21fd92 / 0x21fe33, 0x2177e1, 0x214fd1, 0x217906, 0x1c6e84). The slot is a by-value PlayerSlot_t.
    // The loop is a range-based for over the vector: with a hand-written cursor / end pair the same instructions come
    // out with other registers wherever the caller keeps `this` or a second value alive across the search (talent
    // overrides server.dll:0x34d680 / 0x34dd70 / 0x351500, FUN_1c5bd0); the range form gives the shipped registers in
    // all of them and in every caller recorded before (ps3, work/cal/ps3/fam.sh).
    CDACPlayerState* GetPlayerStateForModify(PlayerSlot_t slot)
    {
        for (CDACPlayerState* pPlayer : m_vecPlayerStates) {
            if (slot.m_Data == pPlayer->m_unPlayerSlot.m_Data) {
                ++pPlayer->m_nChangeNumber;
                return pPlayer;
            }
        }
        return nullptr;
    }
    // guess: name. The read-only form of the finder above (no change-number bump): the game modes' OnSaveGameLoaded
    // overrides re-resolve their cached player-state pointers with it (server.dll 0x216bd0 / 0x216c3a).
    CDACPlayerState* GetPlayerState(PlayerSlot_t slot)
    {
        for (CDACPlayerState* pPlayer : m_vecPlayerStates) {
            if (slot.m_Data == pPlayer->m_unPlayerSlot.m_Data)
                return pPlayer;
        }
        return nullptr;
    }
    // guess: names. server.dll:0x1c0120 (1,088 B): entity indexes of up to nCount random units of a team, placeable items left out;
    // with a keyword list only units that have one of the keywords
    void SelectRandomUnits(CUtlVector<int32_t>& vecEntIndexes, int nCount, int nTeam, const CUtlVector<EUnitKeyword>& vecKeywords);
    // guess: names. server.dll:0x1c8c90 (1,076 B): "kill_all_bots", "kill_random_bot" or "kill_self" (the account's own player),
    // sent as the command of a chat wheel message (0x1c9338); not on the public Steam universe unless it is a test app
    void RunChatWheelCheat(uint32_t unAccountID, const char* pszCommand);
    void SendBotChatLine(PlayerSlot_t slot, const char* pszCategory); // server.dll:0x1c9bf0 (303 B) guess: name; picks a random bot chat wheel line for category and sends it
    // server.dll:0x1b4380 (491 B + chunks): builds and sends the sound-event message for pszSoundName on pUnit; -1
    // when no combat is being recorded (m_pRoundCombat null). pOrigin is optional. guess: name and parameter names
    // (signature of the recorded callers, e.g. work/src/server.dll/0x167970_CDAC_Ability_CasterSound.cpp).
    int EmitSoundOnUnit(CDAC_NPC* pUnit, bool bBroadcast, const char* pszSoundName, const Vector* pOrigin, bool bLocal);
    void SellUnit(PlayerSlot_t slot, int nEntIndex); // server.dll:0x1c52d0 (478 B) guess: name; mac552 server 0x3ffc40 (slot, entity index)
    // server.dll:0x1c5bd0 (429 B): both players human -> the first player's account id is added once to the second
    // player's m_vecAccountIDs (called by the client-command handler, server.dll:0x1ca9e9). guess: parameter names.
    void FUN_1c5bd0(PlayerSlot_t unPlayerSlot, PlayerSlot_t unOtherPlayerSlot);
    void RemoveAllUnits(PlayerSlot_t slot); // server.dll:0x1c6e80 (400 B) guess: name; walks the player's m_vecUnits backwards through the inlined CDACPlayerState::RemoveUnit (str "CDACPlayerState::RemoveUnit")
    // src: mac552 __PRETTY_FUNCTION__ "void CDACGameRules::CheckQueueDropItemsFromRoundLoss(const CDACPlayerState *, const
    //      CDACPlayerState *)" (server.dll:0x1c3620, 265 B); guess: parameter names (the second player's dropped items go to the first)
    void CheckQueueDropItemsFromRoundLoss(const CDACPlayerState* pWinner, const CDACPlayerState* pLoser);
    bool DoesGameMeetEndCriteria(); // server.dll:0x1ab520 (505 B) src: str "DoesGameMeetEndCriteria: true (all players signed out)\n"
    void ApplyCombatAssignments(); // server.dll:0x1bdaa0 (433 B) guess: name
    void Internal_PauseGame(); // server.dll:0x1ab420 (247 B) src: mac552 __PRETTY_FUNCTION__ "void CDACGameRules::Internal_PauseGame()"
    void ApplyTeamSynergies(int nTeam); // server.dll:0x1bfb70 (1,443 B) guess: name; clamps/records active team synergies and picks random target units
    void ReturnUnitsToPool(int nUnitID, int nCount); // server.dll:0x1bc900 (321 B) guess: name; appends nCount copies of the unit id to its draft tier's pool vector (callers: unit sold / removed, 0x34d7d0, 0x32d820, 0x328ab3)
    void LevelInitPostEntity(); // server.dll:0x1a6170 (368 B) guess: name
    void LoadSaveGameFile(const char* pszFilename); // server.dll:0x1cedb0 guess: name
    void StartDefaultTestMatch(); // server.dll:0x1cc9f0 guess: name
    void UpdatePublicPostMatchStats(const CDACPlayerState* pPlayer); // server.dll:0x1c2430 (528 B, 3 chunks) guess: name
    void SelectItemChoiceReward(PlayerSlot_t slot, int32_t nRewardID, int32_t nChoiceIndex); // server.dll:0x1c58d0 (459 B, 6 chunks) guess: name
    // guess: name; finds the next unused player slot above all player states and spectators (inlined in StartNewGame: 0x21a5d0, 0x21f500)
    PlayerSlot_t GetNextAvailablePlayerSlot() const
    {
        PlayerSlot_t unMaxSlot;
        for (CDACPlayerState* pPlayer : m_vecPlayerStates) {
            unMaxSlot = (pPlayer->m_unPlayerSlot > unMaxSlot) ? pPlayer->m_unPlayerSlot : unMaxSlot;
        }
        FOR_EACH_MAP_FAST(m_mapAccountIDToSpectatorSlot, i) {
            unMaxSlot = (m_mapAccountIDToSpectatorSlot[i] > unMaxSlot) ? m_mapAccountIDToSpectatorSlot[i] : unMaxSlot;
        }
        return PlayerSlot_t{ static_cast<uint8_t>(unMaxSlot.m_Data + 1) };
    }
    // server.dll:0x1cc160 (848 B) guess: name; allocates & initializes a CDACPlayerState and attaches pBot
    CDACPlayerState* CreatePlayerState(PlayerSlot_t unPlayerSlot, EDACLobbyTeam eLobbyTeam, bool bHumanPlayer, IDACPlayerBot* pBot);

    uint8_t m_OpaqueRuleStateC8[0x60];                 // +0x0c8..+0x128 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_vecItemAssignments (+0x128)
    CUtlVector<DACItemAssignment_t> m_vecItemAssignments; // +0x128 guess: name; filled per round, each item gets a random player (server.dll:0x1b5d30)
    uint8_t m_OpaqueRuleState140[0x18];                // +0x140..+0x158 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_eGameState (+0x158)
    int32_t m_eGameState;                              // +0x158 src: assert text "m_eGameState == EGameState_Playing" (Internal_PauseGame 0x1ab477 compares it with 1)
    uint8_t m_OpaqueRuleState15C[0x20];                // +0x15c..+0x17c // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_flStateEndTime (+0x17c)
    float m_flStateEndTime;                            // +0x17c guess: name; Internal_PauseGame stores (this - curtime) as the paused remainder and zeroes it
    uint8_t m_OpaqueRuleState180[0x04];                // +0x180..+0x184 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_bSuppressZombieCleanup (+0x184)
    bool m_bSuppressZombieCleanup;                      // +0x184 src: guess - skips VestureZombieNeverDie cleanup at 0x1764d3
    bool m_bSuppressAttacks;                           // +0x185 src: guess - checked before alive and disarm tests at server.dll:0x1565c8
    int32_t m_nRoundNumber;                            // +0x188 guess: name; printed as "round %u" by CalculateCombatAssignments (0x2106c7 / 0x2106db) and used as the wave key (0x2103bf)
    uint8_t m_OpaqueRuleState18C[0x20];                // +0x18c..+0x1ac // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_nActiveRoundId (+0x1ac)
    int32_t m_nActiveRoundId;                          // +0x1ac
    uint8_t m_OpaqueRuleState1B0[0x10];                // +0x1b0..+0x1c0 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_vecUnitPool (+0x1c0)
    CUtlVector<int32_t> m_vecUnitPool[5];              // +0x1c0..+0x238 guess: name; the shared draft pool: one vector of unit ids per draft tier 1..5 (index DACUnitDef::m_nDraftTier - 1); ctor 0x1a4540 constructs 5 vectors here, 0x1bc900 appends to them
    uint8_t m_OpaqueRuleState238[0x24];                // +0x238..+0x25c // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_nActiveCombatId (+0x25c)
    int32_t m_nActiveCombatId;                         // +0x25c
    uint8_t m_OpaqueRuleState260[0x10];                // +0x260..+0x270 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_mapAccountIDToSpectatorSlot (+0x270)
    CUtlMap<uint32_t, PlayerSlot_t, int, CDefLess<uint32_t>> m_mapAccountIDToSpectatorSlot; // +0x270..+0x2a0 guess: name; maps spectator account ID to assigned PlayerSlot_t (server.dll:0x1aaaa0)
    CUtlVector<uint32_t> m_vecSpectatorAccountIDs;     // +0x2a0..+0x2b8 guess: name; active spectator account IDs (server.dll:0x1aaaa0)
    CUtlVector<PlayerSlot_t> m_vecFreeSpectatorSlots;  // +0x2b8..+0x2d0 guess: name; pool of free spectator slots (server.dll:0x1aaaa0)
    uint8_t m_OpaqueRuleState2D0[0x18];                // +0x2d0..+0x2e8 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_nActionSequence (+0x2e8)
    int32_t m_nActionSequence;                         // +0x2e8 guess: name; initialized to -1 in ctor 0x1a47f6, incremented in SelectItemChoiceReward (0x1c58d0)
    uint8_t m_OpaqueRuleState2EC[0x0c];                // +0x2ec..+0x2f8 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_pRoundCombat (+0x2f8)
    CMsgRoundCombat* m_pRoundCombat;                   // +0x2f8 guess: name; the protobuf record of the combat being simulated: the combat-log family 0x1b1750..0x1b4100 prints round_number (+0x78) / player_player_slot (+0x8c) / the opponent oneof (+0x94, case +0x98 == 9) from it and appends CMsgCombatEvent entries to its `events` field (+0x30, RepeatedPtrFieldBase::Add 0x20dca0)
    uint8_t m_OpaqueRuleState300[0x18];                // +0x300..+0x318 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_vecPlayerSlots (+0x318)
    CUtlVector<CDACPlayerSlotEntry*> m_vecPlayerSlots; // +0x318
    uint8_t m_OpaqueRuleState330[0x78];                // +0x330..+0x3a8 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_vecPlayerStates (+0x3a8)
    CUtlVector<CDACPlayerState*> m_vecPlayerStates;    // +0x3a8 guess: name; one CDACPlayerState per player slot: the game modes search it by m_unPlayerSlot (0x217900, 0x219460, 0x2177d4: count at +0x3a8, elements at +0x3b0)
    uint8_t m_OpaqueRuleState3C0[0x58];                // +0x3c0..+0x418 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_OpaquePublicPostMatchStats (+0x418)
    alignas(8) uint8_t m_OpaquePublicPostMatchStats[0x40]; // +0x418..+0x458 // RULE-EXCEPTION: filler-member, CMsgPublicPostMatchStats value (ctor 0x1a4912; dac_gamemessages.pb.h omitted here to avoid clashing with server_dac_combat_gesture.h)
    CUtlHashMap<CMsgCombatEvent*, bool> m_mapParticleUpdates; // src: guess - 0x2ccc25 inserts (event, false) on particle updates
    uint8_t m_OpaqueRuleState4B0[0x38];                // +0x4b0..+0x4e8 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_bPendingUpdate (+0x4e8)
    bool m_bPendingUpdate;                             // +0x4e8 guess: name; zeroed in ctor 0x1a4a39, set in SelectItemChoiceReward (0x1c58d0)
    uint8_t m_OpaqueRuleState4E9[0x5df];               // +0x4e9..+0xac8 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_pMatchSubSystem (+0xac8)
    IDACSubSystemReset* m_pMatchSubSystem;             // +0xac8
    uint8_t m_OpaqueRuleStateAD0[0x70];                // +0xad0..+0xb40 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_nCombatStartTick (+0xb40); ctor 0x1a4540 leaves +0xad0..+0xb38 uninitialised and zeroes a pointer-sized member at +0xb38; no reader or writer found through g_pDACGameRules or in the class-tagged methods
    int32_t m_nCombatStartTick;                        // +0xb40 guess: name; 9 readers compare it with gpGlobals->tickcount (`tickcount >= m_nCombatStartTick`, e.g. 0xce582, 0x2bd346); ctor zeroes it as a dword
    bool m_bPaused;                                    // +0xb44 src: assert text "!m_bPaused" (Internal_PauseGame 0x1ab426)
    uint8_t m_OpaqueRuleStateB45[0x07];                // +0xb45..+0xb4c // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state (ctor 0x1a4540 zeroes +0xb44 as 2 bytes, +0xb48 as 8) before m_flPausedTimeRemaining (+0xb4c)
    float m_flPausedTimeRemaining;                     // +0xb4c guess: name; m_flStateEndTime - curtime at the pause
    uint8_t m_OpaqueRuleStateB50[0x08];                // +0xb50..+0xb58 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_pGameMode (+0xb58); +0xb50 is a flag byte zeroed by the ctor
    CDACGameMode* m_pGameMode;                         // +0xb58 ctor 0x1a4540 zeroes it; 169 open readers call CDACGameMode virtuals through it (map 1.4); guess: name
    uint8_t m_OpaqueRuleStateB60[0x08];                // +0xb60..+0xb68 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state after m_pGameMode, not read by the functions seen so far
    bool m_bEndWhenHumanPlayerDies;                    // +0xb68 guess: name; DoesGameMeetEndCriteria 0x1ab598 tests it for "single human player dead"
    bool m_bIsTestMode;                                // +0xb69 name as in server_gamemodes.h CDACGameRulesGMView; "local human player disconnected", no round limit
    uint8_t m_OpaqueRuleStateB6A[0x2e];                // +0xb6a..+0xb98 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_OpaqueInitData (+0xb98)
    alignas(8) uint8_t m_OpaqueInitData[0x58];         // +0xb98..+0xbf0 // RULE-EXCEPTION: filler-member, CMsgClientToServerInitData value (ctor 0x1a4a6c; dac_gamemessages.pb.h omitted here to avoid clashing with server_dac_combat_gesture.h)
    CUtlVector<DACTeamKeywordState_t> m_vecTeamKeywords[2]; // +0xbf0 guess: name; [0] team 2, [1] team 3 (0x1b5111 fills +0xbf0 with 2 and +0xc08 with 3; 0x14aa50 reads them)
    CUtlVector<CDAC_NPC*> m_vecTeamUnits[2];           // +0xc20 guess: name; [0] team 2, [1] every other team (chosen at server.dll:0x1c014a)
    uint8_t m_OpaqueRuleStateC50[0x830];               // +0xc50..+0x1480 // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules state before m_vecCombatAssignments (+0x1480)
    CUtlVector<DACCombatAssignment_t> m_vecCombatAssignments; // +0x1480 guess: name; 0x1bdaa0 walks it (0x20-byte elements) and stores the opponents in the player states
};
static_assert(offsetof(CDACGameRules, m_eGameState) == 0x158, "CDACGameRules::m_eGameState");
static_assert(offsetof(CDACGameRules, m_flStateEndTime) == 0x17c, "CDACGameRules::m_flStateEndTime");
static_assert(offsetof(CDACGameRules, m_bPaused) == 0xb44, "CDACGameRules::m_bPaused");
static_assert(offsetof(CDACGameRules, m_flPausedTimeRemaining) == 0xb4c, "CDACGameRules::m_flPausedTimeRemaining");
static_assert(offsetof(CDACGameRules, m_bSuppressZombieCleanup) == 0x184, "CDACGameRules::m_bSuppressZombieCleanup");
static_assert(offsetof(CDACGameRules, m_nRoundNumber) == 0x188, "CDACGameRules::m_nRoundNumber");
static_assert(offsetof(CDACGameRules, m_nActiveRoundId) == 0x1ac, "CDACGameRules::m_nActiveRoundId");
static_assert(offsetof(CDACGameRules, m_vecUnitPool) == 0x1c0, "CDACGameRules::m_vecUnitPool");
static_assert(offsetof(CDACGameRules, m_nActiveCombatId) == 0x25c, "CDACGameRules::m_nActiveCombatId");
static_assert(offsetof(CDACGameRules, m_mapAccountIDToSpectatorSlot) == 0x270, "CDACGameRules::m_mapAccountIDToSpectatorSlot");
static_assert(offsetof(CDACGameRules, m_vecSpectatorAccountIDs) == 0x2a0, "CDACGameRules::m_vecSpectatorAccountIDs");
static_assert(offsetof(CDACGameRules, m_vecFreeSpectatorSlots) == 0x2b8, "CDACGameRules::m_vecFreeSpectatorSlots");
static_assert(offsetof(CDACGameRules, m_pRoundCombat) == 0x2f8, "CDACGameRules::m_pRoundCombat");
static_assert(offsetof(CDACGameRules, m_vecPlayerSlots) == 0x318, "CDACGameRules::m_vecPlayerSlots");
static_assert(offsetof(CDACGameRules, m_vecPlayerStates) == 0x3a8, "CDACGameRules::m_vecPlayerStates");
static_assert(offsetof(CDACGameRules, m_mapParticleUpdates) == 0x458, "CDACGameRules::m_mapParticleUpdates");
static_assert(offsetof(CDACGameRules, m_pMatchSubSystem) == 0xac8, "CDACGameRules::m_pMatchSubSystem");
static_assert(offsetof(CDACGameRules, m_nCombatStartTick) == 0xb40, "CDACGameRules::m_nCombatStartTick");
static_assert(offsetof(CDACGameRules, m_pGameMode) == 0xb58, "CDACGameRules::m_pGameMode");
static_assert(offsetof(CDACGameRules, m_bIsTestMode) == 0xb69, "CDACGameRules::m_bIsTestMode");
static_assert(offsetof(CDACGameRules, m_vecTeamKeywords) == 0xbf0, "CDACGameRules::m_vecTeamKeywords");
static_assert(offsetof(CDACGameRules, m_vecCombatAssignments) == 0x1480, "CDACGameRules::m_vecCombatAssignments");

static_assert(offsetof(CDACGameRules, m_vecTeamKeywords) == 0xbf0, "CDACGameRules::m_vecTeamKeywords");

extern CDACGameRules* g_pDACGameRules; // src: server.dll:0x12b5fc0 (the gamerules singleton; other headers keep their own views of it)
static_assert(offsetof(CDACGameRules, m_bSuppressAttacks) == 0x185, "CDACGameRules::m_bSuppressAttacks");
static_assert(offsetof(CDACGameRules, m_nActionSequence) == 0x2e8, "CDACGameRules::m_nActionSequence");
static_assert(offsetof(CDACGameRules, m_OpaquePublicPostMatchStats) == 0x418, "CDACGameRules::m_OpaquePublicPostMatchStats");
static_assert(offsetof(CDACGameRules, m_bPendingUpdate) == 0x4e8, "CDACGameRules::m_bPendingUpdate");
static_assert(offsetof(CDACGameRules, m_OpaqueInitData) == 0xb98, "CDACGameRules::m_OpaqueInitData");
