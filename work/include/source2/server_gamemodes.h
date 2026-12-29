#pragma once
// src: schema (work/schemas/server.dll.json: CDACGameMode 0x10 [2 fields],
//      CDAC_GM_Normal 0x98 [5 fields], CDAC_GM_Turbo 0x98 [0 fields],
//      CDAC_GM_Duos 0x328 [6 fields], CDAC_GM_Puzzle 0x80 [6 fields],
//      CDAC_GM_Sandbox 0x30 [4 fields], CDAC_GM_Streetfight 0xb0 [5 fields]);
//      RTTI (.?AVCDACGameMode@@, .?AVCDAC_GM_Normal@@, .?AVCDAC_GM_Turbo@@,
//      .?AVCDAC_GM_Duos@@, .?AVCDAC_GM_Puzzle@@, .?AVCDAC_GM_Sandbox@@, .?AVCDAC_GM_Streetfight@@)
// Standalone Source 2 server DAC game mode hierarchy header (reads server_entities.h & gameeventmanager.h read-only).

#include <initializer_list>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <utility>

#include "server_entities.h"
#include "gameeventmanager.h"
#include "dac_definitions.h"
#include "dac_item_choice_reward.h"
#include "dac_shareddefs.h"
#include "dac_unit_state.h"
#include "kv3_transfer_load_context.h" // CDAC_KV3Value, CDAC_KV3MemberName, CKV3TransferLoadContext
#include "tier1/utlhashmaplarge.h"
#include "tier1/utlpair.h"

#include "tier0/dbg.h" // AssertSiteInfo_t, AssertMsg_ConditionFailed (the one declaration of the import), AssertAt

extern "C" {
__declspec(dllimport) void Msg(const char* pszFmt, ...); // src: imp:tier0.dll!Msg
}

// Assert of the game-mode sources whose file and line are not read yet: the same tier0 site record as AssertAt
// (tier0/dbg.h) with the function name given by the caller and no file / line text. New code uses AssertAt with the
// shipped file name and line (every shipped site is a full 0x38-byte record).
#define DAC_GM_ASSERT(expr, fn) \
    do { \
        if (!(expr)) { \
            static AssertSiteState_t s_AssertState; \
            static const AssertSiteInfo_t s_site = { &s_AssertState, nullptr, nullptr, fn, #expr, nullptr, 0x14 }; \
            if (AssertMsg_ConditionFailed(&s_site, "Assertion Failed in function %s():\n%s", fn, #expr)) { \
                __debugbreak(); \
            } \
        } \
    } while (0)

void DAC_KV3LoadInt32(CKV3TransferLoadContext* pCtx, const CDAC_KV3MemberName& name, int32_t* pOut, const int32_t* pDefault);  // src: server.dll:0x0c7340
void DAC_KV3LoadUint8(CKV3TransferLoadContext* pCtx, const CDAC_KV3MemberName& name, uint8_t* pOut, const uint32_t* pDefault); // src: server.dll:0x0c07b0

// ---- Growable int vector for server.dll:0x0c8d60 & 0x1d7e50 ----
namespace dac_utl {
int32_t CalcNewAllocationCount(int32_t nAllocCount, int32_t nGrowSize, int32_t nNewSize, int32_t nBytesItem); // src: server.dll:0xbdc690
void* ReallocMemory(void* pMem, bool bWasAllocated, size_t nNewBytes, size_t nOldBytes);                      // src: server.dll:0xbdc610
}

class CDAC_IntMemory {
public:
    int32_t* m_pMemory;
    int32_t m_nAllocationCount;
    uint32_t m_nGrowSize;

    CDAC_IntMemory() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}

    void Grow(int32_t nNum = 1) {
        if ((m_nGrowSize & 0x40000000u) != 0) {
            return;
        }
        int32_t nRequested = m_nAllocationCount + nNum;
        int32_t nNewAlloc = dac_utl::CalcNewAllocationCount(
            m_nAllocationCount, static_cast<int32_t>(m_nGrowSize & 0x3FFFFFFFu), nRequested, sizeof(int32_t));
        if (nNewAlloc < nRequested) {
            if (nNewAlloc == 0 && static_cast<int32_t>(nNewAlloc - 1) >= nRequested) {
                --nNewAlloc;
            } else {
                while (nNewAlloc < nRequested) {
                    nNewAlloc = (nNewAlloc + nRequested) / 2;
                }
            }
        }
        m_pMemory = static_cast<int32_t*>(dac_utl::ReallocMemory(
            m_pMemory,
            (m_nGrowSize & 0xC0000000u) == 0,
            static_cast<size_t>(nNewAlloc) * sizeof(int32_t),
            static_cast<size_t>(m_nAllocationCount) * sizeof(int32_t)));
        if ((m_nGrowSize & 0xC0000000u) != 0) {
            m_nGrowSize &= 0x3FFFFFFFu;
        }
        m_nAllocationCount = nNewAlloc;
    }
};

class CDAC_IntVector {
public:
    int32_t m_Size;
    CDAC_IntMemory m_Memory;

    CDAC_IntVector() : m_Size(0), m_Memory() {}
    CDAC_IntVector(std::initializer_list<int32_t> init); // src: server.dll:0x1f06d0

    void AddToTail(int32_t nValue) {
        int32_t nIndex = m_Size;
        if (nIndex == m_Memory.m_nAllocationCount) {
            m_Memory.Grow(1);
        }
        ++m_Size;
        m_Memory.m_pMemory[nIndex] = nValue;
    }
};
static_assert(sizeof(CDAC_IntVector) == 0x18, "CDAC_IntVector size");

// ---- Player slot value type ----
#include "dac_player_slot.h" // PlayerSlot_t, INVALID_PLAYER_SLOT

inline bool operator==(uint8_t a, const PlayerSlot_t& b) { return a == b.m_Data; }
inline bool operator!=(uint8_t a, const PlayerSlot_t& b) { return a != b.m_Data; }
inline bool operator>(const PlayerSlot_t& a, const PlayerSlot_t& b) { return a.m_Data > b.m_Data; }

// ---- One combat assignment of a round (output element of the game modes' CalculateCombatAssignments, slot 35;
//      str "CalculateCombatAssignments: ..."). guess: type and member names. sizeof 0x20 from the vector growth in
//      server.dll:0x210390 (`mov r9d,0x20`); default values from the element constructor inlined there. The kinds
//      follow the CMsgRoundCombat opponent oneof (3 = opponent_neutral_wave). ----
struct DACCombatAssignment_t {
    PlayerSlot_t m_unPlayerSlot;                 // +0x00
    int32_t m_eOpponentKind = 0;                 // +0x04 3 = neutral wave (server.dll:0x210503)
    PlayerSlot_t m_unOpponentSlot;               // +0x08 zeroed by the constructor, not written by the neutral-wave path
    int32_t m_nOpponentValue;                    // +0x0c guess: not initialised by the constructor, no writer typed yet
    PlayerSlot_t m_unOpponentPlayerSlot;         // +0x10 guess: name; the opposing player of a player-versus-player assignment (kind 1): Puzzle / Sandbox / Tutorial CalculateCombatAssignments store their enemy slot here (server.dll:0x214710)
    const DAC_WaveData_t* m_pNeutralWave = nullptr; // +0x18 the wave definition of a neutral round (server.dll:0x21050a)
};
static_assert(offsetof(DACCombatAssignment_t, m_unOpponentPlayerSlot) == 0x10, "DACCombatAssignment_t::m_unOpponentPlayerSlot");
static_assert(sizeof(DACCombatAssignment_t) == 0x20, "DACCombatAssignment_t size");

// ---- Item slots of one player (str "CDACPlayerItemSlots::RemoveItem", "Verify_SlotIndexIsNotEmpty failed.") ----
// One slot: the item definition and the unit it is assigned to. Member names from the KV3 keys of the slot loader
// server.dll:0x0b83e0 ("m_unItemID" is resolved through IDACGameManager::FindItemDefinition into +0x00,
// "m_nAssignedUnitEntIndex" is loaded into +0x08).
// The slot type is the schema class DACItemSlot (dac_shareddefs.h; RTTI .?AUDACItemSlot@@ in server.dll;
// mac552 __PRETTY_FUNCTION__ "int CDACPlayerItemSlots::AddItem(DACItemSlot)", "void CDACPlayerState::OnItemRemoved(const
// DACItemSlot &)"). It replaces the former guessed element struct CDACPlayerItemSlot (same two members).

#define DAC_SHAREDDEFS_H_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\dac\\dac_shareddefs.h" // src: assert site record server.dll:0xde6438
#define DAC_SHAREDDEFS_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\dac\\dac_shareddefs.cpp" // src: assert site records (server.dll:0xde6700 ..)

struct CDACPlayerState;
class CKV3TransferSaveContext; // src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::KV3TransferPreSave(CKV3TransferSaveContext *) const"

// ---- A per-player component that knows which players link to it (schema CDACPlayerLinkableComponent, sizeof 0x20;
//      mac552 __PRETTY_FUNCTION__ "virtual CDACPlayerLinkableComponent::~CDACPlayerLinkableComponent()",
//      "void CDACPlayerLinkableComponent::LinkParent(CDACPlayerState *)", "void CDACPlayerLinkableComponent::
//      UnlinkParent(CDACPlayerState *)"; four virtual slots on Windows, see the class). The worker header
//      w218_dac_player_components_load.h declares the same class for the KV3 load sources (element type
//      CUtlVectorKV3<uint8_t>): do not include it with this header. ----
class CDACPlayerLinkableComponent {
public:
    // The destructor body is expanded in every derived deleting destructor (server.dll:0x325620, 0x325f90, ..):
    // assert site dac_shareddefs.cpp line 989.
    // RTTI vtables server.dll:0xde6740 / 0xde66e0 / 0xde65d8 / 0xde6348 have four slots, in the order of every
    // KV3-transferred class (compare CDACGameMode): the schema binding getter (0x380b20 -> 0xbd9e10), the KV3 save
    // (0xbae00), the KV3 load (0xbafd0), the destructor (0x325980). ~CDACPlayerState deletes through slot 3
    // (server.dll:0x327a99 `call [rax+0x18]`).
    virtual void* Schema_DynamicBinding();                   // slot 0
    virtual void SaveToKV3(CKV3TransferSaveContext* pCtx);   // slot 1
    virtual void LoadFromKV3(CKV3TransferLoadContext* pCtx); // slot 2
    virtual ~CDACPlayerLinkableComponent();                  // slot 3

    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xbab20, the body of slot 1. guess: name
    void LinkParent(CDACPlayerState* pPlayer);   // src: server.dll:0x3256f0 (303 B); assert line 1000
    void UnlinkParent(CDACPlayerState* pPlayer); // src: mac552 server 0x5d6a50; inline in the Windows callers (0x327a20, 0x1d7f50, ..)
    // guess: name. The linked players, resolved from the slots; returned by value (server.dll:0x325820, 342 B; mac552 0x5d6b10)
    CUtlVector<CDACPlayerState*> GetParentPlayers() const;
    // src: assert site server.dll:0xde6438 (dac_shareddefs.h line 790, "CDACPlayerLinkableComponent::Verify_PlayerSlotIsLinked",
    //      "bIsLinked"); expanded in QueuePostCombatTransfer server.dll:0x326ad9..0x326b23
    bool Verify_PlayerSlotIsLinked(PlayerSlot_t unPlayerSlot) const
    {
        bool bIsLinked = m_vecParentPlayerSlots.HasElement(unPlayerSlot);
        AssertMsgAt(bIsLinked, "Verify_PlayerSlotIsLinked failed.", DAC_SHAREDDEFS_H_FILE, 790);
        return bIsLinked;
    }

    CUtlVector<PlayerSlot_t> m_vecParentPlayerSlots; // +0x08 schema
};
static_assert(offsetof(CDACPlayerLinkableComponent, m_vecParentPlayerSlots) == 0x08, "CDACPlayerLinkableComponent::m_vecParentPlayerSlots");
static_assert(sizeof(CDACPlayerLinkableComponent) == 0x20, "CDACPlayerLinkableComponent size");

inline CDACPlayerLinkableComponent::~CDACPlayerLinkableComponent()
{
    AssertAt(m_vecParentPlayerSlots.IsEmpty(), DAC_SHAREDDEFS_FILE, 989);
}

// schema sizeof 0x90: the linkable base, the slot vector and the pending-transfer map (destroyed by server.dll:0x1dd410).
class CDACPlayerItemSlots : public CDACPlayerLinkableComponent {
public:
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xbb790 (248 B). guess: name
    void RemoveItem(int nSlotIndex); // server.dll:0x326880 (586 B) str "CDACPlayerItemSlots::RemoveItem"
    // src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerItemSlots::ClearAssignmentsForUnit(int, bool)" (server.dll:0x326730, 321 B;
    //      the same text names the copy expanded in 0x3287d0); guess: the bool's name (true = the players are not told)
    void ClearAssignmentsForUnit(int nEntIndex, bool bSkipNotify);
    // server.dll:0x3263b0: stores the unit in the slot; asserts "Verify_SlotIndexIsNotEmpty failed." guess: name
    void AssignSlotToUnit(int nSlotIndex, int nEntIndex);
    // src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerItemSlots::QueuePostCombatTransfer(int, PlayerSlot_t, PlayerSlot_t)"
    //      (server.dll:0x326ad0, 508 B); guess: parameter names (CDACGameRules::CheckQueueDropItemsFromRoundLoss passes
    //      the slot index, the losing player's slot, the winning player's slot)
    void QueuePostCombatTransfer(int nSlotIndex, PlayerSlot_t unFromPlayerSlot, PlayerSlot_t unToPlayerSlot);
    // src: assert sites server.dll:0xde6598 / 0xde6560 (dac_shareddefs.cpp lines 1298 / 1309, function names
    //      "CDACPlayerItemSlots::Verify_SlotIndexIsValid" / "CDACPlayerItemSlots::Verify_SlotIndexIsNotEmpty"); mac552
    //      server 0x5d7800 is the out-of-line NotEmpty check (called with the slot index by QueuePostCombatTransfer)
    bool Verify_SlotIndexIsValid(int nSlotIndex) const;
    bool Verify_SlotIndexIsNotEmpty(int nSlotIndex) const;

    // guess: name and members (the two player slots QueuePostCombatTransfer stores, server.dll:0x326c4e / 0x326c5d)
    struct PendingTransfer_t {
        PlayerSlot_t m_unFromPlayerSlot; // +0x00
        PlayerSlot_t m_unToPlayerSlot;   // +0x01
    };

    CUtlVector<DACItemSlot> m_vecItemSlots; // +0x20 schema; count +0x20 / elements +0x28 (RemoveItem 0x326898 bounds check, game-mode ResetPlayer loops)
    // guess: name m_mapSlotIndexToPendingTransfer (this header's earlier comment; not a schema field). Find inline at server.dll:0x326b6c.. (12-byte nodes: int key,
    //      two slot bytes, link +0x08), insert 0x374270, destructor 0x1dd410
    CUtlHashMapLarge<int, PendingTransfer_t> m_mapSlotIndexToPendingTransfer; // +0x38..+0x90
};
static_assert(offsetof(CDACPlayerItemSlots, m_vecItemSlots) == 0x20, "CDACPlayerItemSlots::m_vecItemSlots");
static_assert(offsetof(CDACPlayerItemSlots, m_mapSlotIndexToPendingTransfer) == 0x38, "CDACPlayerItemSlots::m_mapSlotIndexToPendingTransfer");
static_assert(sizeof(CDACPlayerItemSlots) == 0x90, "CDACPlayerItemSlots size");

// ---- The four linkable components a player state owns (schema server.dll.json; RTTI .?AVCDACPlayerHealth@@,
//      .?AVCDACPlayerWinsLosses@@, .?AVCDACPlayerLevel@@; allocated and default-constructed inline by
//      CDACPlayerState::Init server.dll:0x3284f0: sizes 0x30 / 0x38 / 0x90 / 0x28). The KV3 load sources keep
//      their own declarations (w218_dac_player_components_load.h): do not include both. ----
class CDACPlayerHealth : public CDACPlayerLinkableComponent {
public:
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xbae10 (438 B). guess: name
    CDACPlayerHealth(); // inline in CDACPlayerState::Init (server.dll:0x328557..0x32858d); body with the Init source
    // guess: name and parameter names. server.dll:0x325a50 (314 B): adds nDelta to the health (bit 2 of the flags: not
    // limited to the healable damage; bit 1: the healable damage is left alone), tells the linked players when the
    // health reaches zero and marks the game rules' player states as changed. Called by CDACPlayerState::TakeDamage
    // (negative) and GainHealth (positive); mac552 server 0x5d6d80 is its inner part (three parameters as well).
    void ChangeHealth(int nDelta, int nFlags);

    int32_t m_nHealth = 0;         // +0x20 schema
    int32_t m_nHealableDamage = 0; // +0x24 schema
    int32_t m_nMaximumHealth = 0;  // +0x28 schema
};
static_assert(sizeof(CDACPlayerHealth) == 0x30, "CDACPlayerHealth size");

// src: protobuf enum of dac_gamemessages.proto (mac552 __PRETTY_FUNCTION__ "void CDACPlayerWinsLosses::
//      QueueChangeForCombat(ERoundCombatResult)")
enum ERoundCombatResult : int;
enum ERoundVictoryLevel : int; // protobuf enum of dac_gamemessages.proto (Home / Away x Decisive, Narrow, Flawless, Normal; Draw = 8)

class CDACPlayerWinsLosses : public CDACPlayerLinkableComponent {
public:
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xbb1f0 (567 B). guess: name
    // src: mac552 __PRETTY_FUNCTION__ (server.dll:0x32eb60 holds the assert text; see work/cal/ps1/NOTES.md)
    void QueueChangeForCombat(ERoundCombatResult eResult);
    // src: assert sites server.dll:0xde6668 / 0xde65f8 (dac_shareddefs.cpp lines 1165 / 1185, function names
    //      "CDACPlayerWinsLosses::PeekQueuedWinStreak" / "..LossStreak", expression "false"); no out-of-line copy:
    //      expanded in CDACPlayerState::PreCalculateEndOfRoundRewards (0x32ed0a.., 0x32ed93..) and in 0x325c60
    int PeekQueuedWinStreak() const;
    int PeekQueuedLossStreak() const;
    // src: assert text "!HasQueuedChange()" (site server.dll:0xde66a0, dac_shareddefs.cpp line 1123)
    bool HasQueuedChange() const { return m_eQueuedChange != k_EQueuedChange_None; }

    // guess: type and enumerator names. Values stored by QueueChangeForCombat (server.dll:0x32ec48 / 0x32ec5a / 0x32ec67;
    // mac552 server 0x5d7170): home win 1, away win 2, draw 3.
    enum EQueuedChange : int {
        k_EQueuedChange_None = 0,
        k_EQueuedChange_Win = 1,
        k_EQueuedChange_Loss = 2,
        k_EQueuedChange_Draw = 3,
    };

    int32_t m_nWins = 0;       // +0x20 schema
    int32_t m_nLosses = 0;     // +0x24 schema
    int32_t m_nWinStreak = 0;  // +0x28 schema
    int32_t m_nLossStreak = 0; // +0x2c schema
    // guess: name (non-schema; zeroed by the inline constructor, server.dll:0x3285e7; str "m_pWinsLosses->HasQueuedChange()")
    EQueuedChange m_eQueuedChange = k_EQueuedChange_None; // +0x30
};
static_assert(offsetof(CDACPlayerWinsLosses, m_eQueuedChange) == 0x30, "CDACPlayerWinsLosses::m_eQueuedChange");

// The streaks as they will be once the queued change is applied.
inline int CDACPlayerWinsLosses::PeekQueuedWinStreak() const
{
    switch (m_eQueuedChange) {
    case k_EQueuedChange_None:
        break;
    case k_EQueuedChange_Win:
        return m_nWinStreak + 1;
    case k_EQueuedChange_Loss:
    case k_EQueuedChange_Draw:
        return 0;
    default:
        AssertAt(false, DAC_SHAREDDEFS_FILE, 1165);
        break;
    }
    return m_nWinStreak;
}

inline int CDACPlayerWinsLosses::PeekQueuedLossStreak() const
{
    switch (m_eQueuedChange) {
    case k_EQueuedChange_None:
        break;
    case k_EQueuedChange_Win:
    case k_EQueuedChange_Draw:
        return 0;
    case k_EQueuedChange_Loss:
        return m_nLossStreak + 1;
    default:
        AssertAt(false, DAC_SHAREDDEFS_FILE, 1185);
        break;
    }
    return m_nLossStreak;
}
static_assert(sizeof(CDACPlayerWinsLosses) == 0x38, "CDACPlayerWinsLosses size");

class CDACPlayerLevel : public CDACPlayerLinkableComponent {
public:
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xbbb00 (326 B). guess: name
    CDACPlayerLevel(); // inline in CDACPlayerState::Init (server.dll:0x3286c9..0x328710); body with the Init source
    bool AddExperience(int nExperience); // src: mac552 __PRETTY_FUNCTION__ "bool CDACPlayerLevel::AddExperience(int)"

    int32_t m_nLevel;               // +0x20 schema (computed by the constructor, server.dll:0x3286e5..0x328710)
    int32_t m_nTotalExperience = 0; // +0x24 schema
};
static_assert(sizeof(CDACPlayerLevel) == 0x28, "CDACPlayerLevel size");

// schema server.dll.json: CDAC_Talent, sizeof 0x68 (m_nPlayerSlot +0x48, m_nTeam +0x4c, m_bForceActive +0x50,
// m_uItemDef +0x54); the members before +0x48 are not typed, so the class stays a forward declaration and the
// element-deleting purge of the talent vector is declared as the out-of-line function it is in the binary.
class CDAC_Talent;
template <> void CUtlVector<CDAC_Talent*>::PurgeAndDeleteElements(); // server.dll:0x1f3850 (350 B): deletes every talent (sized delete 0x68), then Purge

// ---- Member types of CDACPlayerState (schema server.dll.json) ----
// The zero angle the default board-buddy state copies (server.dll:0x1134ce0; read by the DACBoardBuddyState class
// ops server.dll:0x0b81a0 and by the CDACPlayerState constructor 0x327520). guess: name.
extern QAngle g_aDefaultBoardBuddyAngle;

// schema DACBoardBuddyState, sizeof 0x18 (m_vPos +0x00, m_aAngle +0x0c)
struct DACBoardBuddyState {
    // the angle is assigned (QAngle::operator=, three float stores at server.dll:0x327520..0x327542)
    DACBoardBuddyState()
    {
        m_vPos.x = 0.0f;
        m_vPos.y = 0.0f;
        m_vPos.z = 0.0f;
        m_aAngle = g_aDefaultBoardBuddyAngle;
    }
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // inlined in server.dll:0xc0d40. guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // inlined in server.dll:0xc1470. guess: name

    Vector m_vPos;   // +0x00 schema
    QAngle m_aAngle; // +0x0c schema
};
static_assert(sizeof(DACBoardBuddyState) == 0x18, "DACBoardBuddyState size");

// guess: type and member names. One clicked map prop of the player's board: 8-byte elements read by
// CDACPlayerState::CollectPublicGameState into CMsgMapProp prop_idx / num_clicks (server.dll:0x32ba19 / 0x32ba23).
struct DACMapPropState_t {
    uint32_t m_unPropIdx;   // +0x00
    uint32_t m_unNumClicks; // +0x04
};

// schema CDACShopUnitState, sizeof 0x28 (m_pUnitDef +0x00, m_nGoldCost +0x08, m_nScore +0x0c, m_vecKeywords +0x10 span 24)
struct CDACShopUnitState {
    ConstDACUnitDefPtrAlias m_pUnitDef = nullptr; // +0x00 schema
    int32_t m_nGoldCost = 0;                      // +0x08 schema
    int32_t m_nScore = 0;                         // +0x0c schema
    // src: mac552 typeinfo "CDACPlayerState::GetUnitKeywords(int, CUtlVectorFixed<EUnitKeyword, 4ul> const&)" (the
    //      keyword list type of a unit definition); server.dll:0xb9d80 and 0xc10d0 save both lists with the same function (0xc0a30),
    //      so 20 of the 24 bytes of the schema are the list and 4 are padding. guess: the element type
    CUtlVectorFixed<EUnitKeyword, 4> m_vecKeywords; // +0x10 schema

    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xb9d80. guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // guess: name
};
static_assert(sizeof(CDACShopUnitState) == 0x28, "CDACShopUnitState size");

// schema CDACTurboShopOfferingState, sizeof 0x2c (m_vecKeywords +0x00 span 20, m_vecUnits +0x14 span 24)
struct CDACTurboShopOfferingState {
    CUtlVectorFixed<EUnitKeyword, 4> m_vecKeywords; // +0x00 schema; guess: the element type
    CUtlVectorFixed<int32_t, 5> m_vecUnits;         // +0x14 schema; guess: the element type (4-byte elements)

    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // inlined in server.dll:0xc10d0. guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // inlined in server.dll:0xc5860. guess: name
};
static_assert(sizeof(CDACTurboShopOfferingState) == 0x2c, "CDACTurboShopOfferingState size");

// schema DACWinLossRecord, sizeof 0xc
struct DACWinLossRecord {
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xba8d0. guess: name

    int32_t m_nWins = 0;   // +0x00 schema
    int32_t m_nLosses = 0; // +0x04 schema
    int32_t m_nDraws = 0;  // +0x08 schema
};
static_assert(sizeof(DACWinLossRecord) == 0xc, "DACWinLossRecord size");

// guess: type and member names. One equipped cosmetic: 12-byte elements read by CollectPublicGameState into
// CMsgPublicPlayerState.LoadoutItem slot / sub_slot / def_index (server.dll:0x32b899..0x32b8c2; the sub slot is a
// 16-bit read).
struct DACPlayerLoadoutItem_t {
    uint32_t m_unSlot;     // +0x00
    uint16_t m_unSubSlot;  // +0x04
    uint32_t m_unDefIndex; // +0x08
};
static_assert(sizeof(DACPlayerLoadoutItem_t) == 0xc, "DACPlayerLoadoutItem_t size");

// guess: type and member names. One event challenge of the player as it was signed out: 20-byte elements,
// default-constructed as zero and filled by CDACGameRules::SignoutPlayer from the player's challenge record
// (server.dll:0x1a990c..0x1a9960). The first three are the values the same code sends as
// CMsgPlayerSignoutData_EventGrantProgress.Challenge slot_id / sequence_id / progress (0x1a9a3e..0x1a9a63, has-bits
// 1 / 2 / 4); the last two (record +0x08 / +0x18) are not sent there: named after the two remaining fields of the
// five-field CMsgPrivatePlayerState.Challenge, unconfirmed.
struct DACPlayerSignoutEntry_t {
    uint32_t m_unSlotID = 0;          // +0x00
    uint32_t m_unSequenceID = 0;      // +0x04
    uint32_t m_unProgress = 0;        // +0x08
    uint32_t m_unInitialProgress = 0; // +0x0c guess (weak)
    uint32_t m_unClaimed = 0;         // +0x10 guess (weak)
};

// The player's bot, if any (schema IDACPlayerBot, sizeof 0x10; RTTI vtables of CDAC_PB_Bot2 / CDAC_ML_Bot: 17 slots,
// the first four as in every KV3-transferred class). Only the slots this header's users need are named.
class IDACPlayerBot {
public:
    IDACPlayerBot() : m_nDifficulty(0) {}
    virtual void* Schema_DynamicBinding();                     // slot 0
    virtual void SaveToKV3(CKV3TransferSaveContext* pCtx);     // slot 1
    virtual void LoadFromKV3(CKV3TransferLoadContext* pCtx);   // slot 2
    virtual ~IDACPlayerBot();                                  // slot 3 (deleted by ~CDACPlayerState, server.dll:0x327b80)
    virtual const char* GetPersonaName() const;                // slot 4 guess: name (CollectPublicGameState 0x32ac74: null -> "Unknown/Unnamed Bot")

    int32_t m_nDifficulty;                                     // +0x08 (zeroed by CDAC_PB_Empty / CDAC_PB_Bot2 ctors)
};
static_assert(sizeof(IDACPlayerBot) == 0x10, "IDACPlayerBot size");

// schema server.dll.json: CDAC_PB_Empty (sizeof 0x10, base IDACPlayerBot); RTTI .?AVCDAC_PB_Empty@@, vtable server.dll:0xdf64f8
class CDAC_PB_Empty : public IDACPlayerBot {
public:
    CDAC_PB_Empty() {}
    ~CDAC_PB_Empty() override;
};
static_assert(sizeof(CDAC_PB_Empty) == 0x10, "CDAC_PB_Empty size");

// Generated protobuf messages (work/protos/gen): two vectors of messages and one message by value.
class CMsgItemChangedOwner;             // dac_gamemessages.pb.h
class CMsgPrivatePlayerState;           // dac_gamemessages.pb.h
class CMsgPrivatePlayerState_Challenge; // dac_gamemessages.pb.h
// CMsgPlayerSignoutData_ChatStats is a by-value member of CDACPlayerState (RTTI vtable server.dll:0xe9f958 stored at
// +0x4b8 by the constructor), so the generated class itself is needed: every unit that includes this header is
// compiled with the protobuf include paths `/Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src`.
#include "dac_gcmessages_server.pb.h"
static_assert(sizeof(CMsgPlayerSignoutData_ChatStats) == 0x28, "CMsgPlayerSignoutData_ChatStats size");

enum EDACLobbyTeam : int; // protobuf enum of dac_gcmessages_common.proto (str "CKV3TransferValHelper<enum EDACLobbyTeam,void>::SaveValue")

// ---- CDACPlayerState (schema server.dll.json: sizeof 0x568, 54 fields) ----
// Layout: constructor server.dll:0x3274f0 (allocated with 0x568 bytes by server.dll:0x1cc160 / 0x1d1930 / 0xbc029),
// destructor 0x327a20, CDACPlayerState::Init 0x3284f0, the KV3 save 0x0bc0d0 (schema member names and addresses) and
// CDACPlayerState::CollectPublicGameState 0x32ab60 (which protobuf field each non-schema member feeds). Notes and the
// per-member evidence table: work/cal/ps1/NOTES.md.
// One synergy of a player: 0x28-byte elements built by server.dll:0x3319b0 and copied one by one by the challenge
// conditions (server.dll:0x319300, 0x319540, 0x31a1f0). guess: type and member names, element type of the vector
struct DACTeamKeywordState_t {
    int32_t m_eKeyword;           // +0x00 EUnitKeyword; compared with ParseEUnitKeyword's result (0x31a313)
    int32_t m_nUnitCount;         // +0x04 compared with DAC_SynergyData_t::m_vecUnitCount[0] (0x31942f)
    int32_t m_nLevel;             // +0x08 above zero when the synergy is active (0x31a318)
    CUtlVector<int32_t> m_vecUnk; // +0x10 not read yet
};
static_assert(sizeof(DACTeamKeywordState_t) == 0x28, "DACTeamKeywordState_t size");

// Filled by server.dll:0x328e50 for 0x329c10. guess: type and member names
struct DACUnitPositions_t {
    CUtlVector<DACBoardPosition_t> m_vecPositions; // +0x00
    int32_t m_nUnderlords = 0;                     // +0x18 units whose definition has "isUnderlord" (0x328f3f)
};
static_assert(sizeof(DACUnitPositions_t) == 0x20, "DACUnitPositions_t size");

class CCombatSpawner; // dac_combat_spawner.h
struct CDACPlayerState {
    CDACPlayerState();  // server.dll:0x3274f0
    ~CDACPlayerState(); // server.dll:0x327a20
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xbc0d0 (8671 B). guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // server.dll:0xbe2b0 (4298 B). guess: name
    // src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::KV3TransferPreSave(CKV3TransferSaveContext *) const"; inlined in 0xbc0d0, its
    // assert site server.dll:0xde6298 (dac_shareddefs.cpp line 1794, "m_vecPendingCombatItemChoiceRewards.IsEmpty()")
    void KV3TransferPreSave(CKV3TransferSaveContext* pContext) const;

    // src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::Init(PlayerSlot_t, EDACLobbyTeam)" (server.dll:0x3284f0)
    void Init(PlayerSlot_t unPlayerSlot, EDACLobbyTeam eLobbyTeam);
    // guess: name. The unit state with this entity index, or null (out of line in mac552 server 0x5dc520; expanded in
    // every Windows caller, e.g. server.dll:0x1c3690).
    CDACUnitState* FindUnitByEntIndex(int nEntIndex) const;
    // server.dll:0x32f540 (1,079 B): the keywords of a unit of this player by value; starts with a copy of the given list.
    // src: mac552 typeinfo "CDACPlayerState::GetUnitKeywords(int, CUtlVectorFixed<EUnitKeyword, 4ul> const&)". The list has
    // the element type of DACUnitDef::m_vecKeywords here, which every caller passes. guess: parameter names
    CUtlVector<EUnitKeyword> GetUnitKeywords(int nEntIndex, const CUtlVectorFixed<int32_t, 4>& vecUnitKeywords);
    // server.dll:0x32fc80 (686 B): collects the units of m_vecUnits (benched units, board row -1, only when the flag is
    // set) and lists their synergies (server.dll:0x3319b0). guess: name
    void CollectSynergies(CUtlVector<DACTeamKeywordState_t>& vecSynergiesOut, bool bIncludeBench);
    // server.dll:0x32c510 (3,892 B): offers new items, none of those in the list. guess: name
    void GenerateItemChoices(const CUtlVector<const DACItemDef*>& vecExcludedItems);
    // server.dll:0x32d560 (698 B): replaces the offered items once per round. guess: name
    void RerollItemChoices();
    // server.dll:0x32d450 (272 B): appends the rewards that were earned during the combat. guess: name
    void AddPendingItemChoiceRewards();
    // server.dll:0x328f80 (703 B): puts the units of a placeable item on free board positions. guess: name
    void AddPlaceableItemUnits(const DACUnitDef* pUnitDef, int nCount);
    // server.dll:0x328e50: the board positions of all units. guess: name
    void CollectUnitPositions(DACUnitPositions_t* pPositionsOut) const;
    // server.dll:0x331240 (802 B): queues the creation of every unit on the board in the spawner of a combat. guess: name
    void QueueCombatSpawns(CCombatSpawner* pSpawner, int nTeam);
    // server.dll:0x32ff30 (4,502 B). guess: name
    void CollectUpgradedUnits(CUtlVector<CDACUnitState*>* pRankTwoOut, CUtlVector<CDACUnitState*>* pRankThreeOut);
    // server.dll:0x331570 (485 B): called with every unit created for a combat; enables the abilities of the unit and calls
    // their OnCombatStart. guess: name
    void EnableUnitAbilities(CDAC_NPC* pUnit);
    // server.dll:0x329c10 (262 B): puts a new unit on the first free bench place, null when the bench is full. guess: name
    CDACUnitState* AddUnitToBench(int nUnitID, int nRank);
    // server.dll:0x329ab0 (347 B): gives the item of a slot to a unit, or to none for nEntIndex <= 0. guess: name
    bool AssignItemToUnit(int nSlotIndex, int nEntIndex);
    void FUN_32db30(); // server.dll:0x32db30 (2337 B): called after both lists are rebuilt (CDACPlayerItemSlots::ClearAssignmentsForUnit)
    // src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::OnItemRemoved(const DACItemSlot &)" (server.dll:0x329510, 479 B)
    void OnItemRemoved(const DACItemSlot& slot);
    // src: mac552 typeinfo "CDACPlayerState::OnItemAddedOrRemoved()" (server.dll:0x3296f0, 636 B; tail-called by OnItemRemoved)
    void OnItemAddedOrRemoved();
    // src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::RemoveUnit(CDACUnitState *, bool)" (mac552 server 0x5dc080;
    //      expanded in every Windows caller, e.g. server.dll:0x329598..0x32964d); assert site server.dll:0xde6180
    //      (dac_shareddefs.cpp line 2510, "bFound"). guess: the bool's name (the unit state is deleted when set).
    void RemoveUnit(CDACUnitState* pUnit, bool bDelete);
    // src: mac552 __PRETTY_FUNCTION__ "CDACUnitState *CDACPlayerState::AddUnit(int, int, DACBoardPosition_t)"
    //      (server.dll:0x329d20, 603 B); assert site server.dll:0xde61b8 (dac_shareddefs.cpp line 2319, "pUnitDef").
    //      guess: parameter names (the first is looked up as a unit definition id, the second is stored as the rank)
    CDACUnitState* AddUnit(int nUnitID, int nRank, DACBoardPosition_t position);
    // src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::TakeDamage(int, int)" (mac552 server 0x5db5d0) and "void
    //      CDACPlayerState::GainHealth(int, int)"; expanded in every Windows caller (server.dll:0x1a4324..0x1a4369,
    //      0x34da85..0x34dac4); assert sites server.dll:0xde62d0 / 0xde6260 (dac_shareddefs.cpp lines 1857 / 1867).
    //      guess: the second parameter's name (handed on to CDACPlayerHealth::ChangeHealth)
    void TakeDamage(int nDamageAmount, int nFlags);
    // server.dll:0x329970 (8 callers): gives the player the item with this definition id (CGiveItemTalent::Init passes
    // DACItemDef::m_nID of the item its "itemName" key names, server.dll:0x34de12)
    void FUN_329970(int nItemID);
    // server.dll:0x32d820: the sale of a unit that is not an underlord (called by CDACGameRules::SellUnit 0x1c5494
    // with the unit state; mac552 server 0x3ffd00.. passes the same two arguments)
    void FUN_32d820(CDACUnitState* pUnit);
    void GainHealth(int nHealAmount, int nFlags);
    // guess: name. server.dll:0x32eb60 (281 B; mac552 server 0x5e2fd0): counts the combat result in the record kept per
    // opponent and queues the win / loss streak change (CDACPlayerWinsLosses::QueueChangeForCombat expanded).
    void QueueCombatResult();
    // src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::PreCalculateEndOfRoundRewards(int)" (server.dll:0x32ec80,
    //      747 B; mac552 server 0x5e3060); assert site server.dll:0xde6100 (dac_shareddefs.cpp line 3661). guess: the
    //      parameter's name (handed to the game mode's round-bonus query)
    void PreCalculateEndOfRoundRewards(int nRound);
    // src: assert text "!pPlayer->HasSignedOut()" (CDACGameRules::SignoutPlayer, which tests m_nFinalPlace != 0 for it:
    //      server.dll:0x1a8f4e)
    bool HasSignedOut() const { return m_nFinalPlace != 0; }
    // src: assert text "m_pHumanPlayer && m_pHumanPlayer->IsHumanPlayer()" (CDAC_GM_TechPrototypeA / Tutorial::StartNewGame)
    bool IsHumanPlayer() const { return m_bHumanPlayer; }

    PlayerSlot_t m_unPlayerSlot;                    // +0x0000 schema
    EDACLobbyTeam m_eLobbyTeam = (EDACLobbyTeam)0;  // +0x0004 schema
    DACBoardBuddyState m_boardBuddyState;           // +0x0008 schema
    CUtlVector<DACMapPropState_t> m_vecPropState;   // +0x0020 guess: name (non-schema; CMsgPublicPlayerState prop_state)
    CDACPlayerHealth* m_pHealth = nullptr;          // +0x0038 guess: name (non-schema; created by Init 0x328598)
    CDACPlayerWinsLosses* m_pWinsLosses = nullptr;  // +0x0040 non-schema; str "m_pWinsLosses->HasQueuedChange()"
    CDACPlayerItemSlots* m_pItemSlots = nullptr;    // +0x0048 non-schema; str "pPlayer->m_pItemSlots == pOpponentPlayer->m_pItemSlots"
    CDACPlayerLevel* m_pLevel = nullptr;            // +0x0050 guess: name (non-schema; created by Init 0x32871b)
    int32_t m_nGold = 1;                            // +0x0058 schema
    bool m_bShopLocked = false;                     // +0x005c schema
    bool m_bBoughtTurboBucketThisGame = false;      // +0x005d schema
    bool m_bUsedTurboBucketReroll = false;          // +0x005e schema
    bool m_bUsedItemRerollThisRound = false;        // +0x005f schema
    float m_flBrawnyKills = 0.0f;                   // +0x0060 schema
    float m_flBrawnyKillsQueued = 0.0f;             // +0x0064 schema
    bool m_bPlayerAbandoned = false;                // +0x0068 schema
    bool m_bKickedForDisconnection = false;         // +0x0069 schema
    bool m_bFreeFirstReroll = false;                // +0x006a schema
    int32_t m_nRerollCost = 0;                      // +0x006c schema
    CUtlVector<CDACUnitState*> m_vecUnits;          // +0x0070 schema; count +0x70 / elements +0x78, compared by m_nEntIndex (server.dll:0x1c3690)
    CUtlVectorFixed<CDACShopUnitState, 5> m_vecShopUnits;            // +0x0088 schema (208 B = 8 + 5 * 0x28)
    CUtlVectorFixed<CDACTurboShopOfferingState, 3> m_vecTurboBuckets; // +0x0158 schema (136 B = 4 + 3 * 0x2c)
    int32_t m_nPartyIndex = 0;                      // +0x01e0 schema
    int32_t m_nDevNextCombatTakeDamage = 0;         // +0x01e4 schema
    bool m_bHumanPlayer = false;                    // +0x01e8 schema
    IDACPlayerBot* m_pPlayerBot = nullptr;          // +0x01f0 schema
    bool m_bIgnoreUnitCombinesOnBoard = false;      // +0x01f8 schema
    int32_t m_nUnitLimitBonus = 0;                  // +0x01fc schema
    int32_t m_nShopCostDelta = 0;                   // +0x0200 schema
    uint32_t m_unGoldSpentInRerollsThisRound = 0;   // +0x0204 schema
    uint32_t m_unGoldSpentInLevelsThisRound = 0;    // +0x0208 schema
    uint32_t m_unGoldSpentInUnitsThisRound = 0;     // +0x020c schema
    uint32_t m_unRerollsThisRound = 0;              // +0x0210 schema
    uint32_t m_unDamageToUnitsThisRound = 0;        // +0x0214 schema
    uint32_t m_unDamageToPlayersThisRound = 0;      // +0x0218 schema
    uint32_t m_unShopGenerationID = 0;              // +0x021c schema
    CUtlVector<DACItemChoiceReward> m_vecItemChoiceRewards; // +0x0220 schema
    CUtlVectorFixed<int32_t, 5> m_vecCurrentRewardTiers;    // +0x0238 schema (24 B = count + 5 ints); guess: the element type
    CUtlVector<uint32_t> m_vecTalentsAvailable;     // +0x0250 schema; uint32 elements (CMsgPublicPlayerState underlord_available_talents, 0x32b018)
    CUtlVector<uint32_t> m_vecTalentsSelected;      // +0x0268 schema; uint32 elements (underlord_selected_talents, 0x32afc8)
    CUtlVector<CDAC_Talent*> m_vecTalents;          // +0x0280 schema; heap talents (0x1f3850 deletes 0x68-byte elements = schema sizeof CDAC_Talent)
    uint32_t m_unUnderlordBuildId = 0;              // +0x0298 schema
    CUtlHashMapLarge<PlayerSlot_t, DACWinLossRecord> m_mapPlayerSlotToWinLossRecord; // +0x02a0..+0x02f8 schema
    uint32_t m_unAccountID = 0;                     // +0x02f8 guess: name (non-schema; CMsgPublicPlayerState account_id, 0x32abc1)
    int32_t m_nRankTier = -1;                       // +0x02fc guess: name (rank_tier, sent when >= 0: 0x32abf9)
    int32_t m_nMMRLevelScore = -1;                  // +0x0300 non-schema; str "pPlayerState->m_nMMRLevelScore >= 0" (tested at server.dll:0x1a828b)
    uint32_t m_unGlobalLeaderboardRank = 0;         // +0x0304 guess: name (global_leaderboard_rank, 0x32ac10)
    uint16_t m_unEventTier = 0;                     // +0x0308 guess: name (event_tier, 16-bit read 0x32ae1f)
    int32_t m_nEventPoints = 0;                     // +0x030c guess: name (written by CDACGameRules 0x1d254f; no reader named yet)
    bool m_bOwnsEvent = false;                      // +0x0310 guess: name (owns_event, 0x32ae34)
    uint32_t m_unPrestigeLevel = 0;                 // +0x0314 guess: name (city_prestige_level, 0x32ae49)
    CUtlVector<DACPlayerLoadoutItem_t> m_vecPlayerLoadout; // +0x0318 guess: name (player_loadout, 0x32b79b)
    bool m_bConnected = true;                       // +0x0330 guess: name (constructed true; tested by EnforceUnitLimit 0x32e52e)
    int32_t m_nLastConnectedRound = -1;             // +0x0334 guess: name (constructed -1; updated by CDACGameRules 0x1ba21e)
    int32_t m_eConnectionStatus = 0;                // +0x0338 guess: name (connection_status, 0x32ab98)
    int64_t m_nChangeNumber = 1;                    // +0x0340 guess: name (non-schema; incremented each time game code fetches the state for modification, 0x217900; sent as CMsgPublicPlayerState sequence_number)
    void* m_pController = nullptr;                  // +0x0348 guess: name and pointee (a pointer: compared 0x1ba941, stored 0x1ce9e0 / 0x1baca8)
    CUtlString m_strPersonaName;                    // +0x0350 guess: name (persona_name, 0x32b081)
    float m_flDisconnectedDuration = 0.0f;          // +0x0358 guess: name (a float accumulated by CDACGameRules 0x1c9230 / 0x1c9540)
    float m_flReconnectGraceTime = 0.0f;            // +0x035c guess: name and type (zeroed with +0x358 by one 8-byte store; no reader found)
    float m_fDisconnectedTime = 0.0f;               // +0x0360 str "pPlayer->m_fDisconnectedTime > 0.0f" (disconnected_time, 0x32abab)
    int32_t m_nFinalPlace = 0;                      // +0x0364 schema
    bool m_bSentPostMatchStats = false;             // +0x0368 schema
    bool m_bQueuedKillForLeftLobby = false;         // +0x0369 schema
    bool m_bCanSelectUnderlord = false;             // +0x036a schema
    CUtlVectorFixed<CDACUnderlordPickerOfferingState, 4> m_vecUnderlordOfferings; // +0x036c schema (36 B = 4 + 4 * 8)
    DACUnderdlordLoadout m_underlordLoadout;        // +0x0390 schema
    CUtlVector<DACTeamKeywordState_t> m_vecBoardSynergies; // +0x0398 guess: name (non-schema); rebuilt by CollectSynergies(.., false)
    CUtlVector<DACTeamKeywordState_t> m_vecAllSynergies;   // +0x03b0 guess: name (non-schema); rebuilt by CollectSynergies(.., true)
    CUtlVector<int32_t> m_vecRoundValues;           // +0x03c8 guess: name (4-byte elements appended by CDACGameRules 0x1bff1a)
    CUtlVector<DACPlayerSignoutEntry_t> m_vecSignoutChallenges; // +0x03e0 guess: name (the challenges CDACGameRules::SignoutPlayer reported for the player, appended at 0x1a9823..0x1a9960)
    CUtlVector<CDACUnitState*> m_vecTrackedUnits;   // +0x03f8 guess: name and pointee (8-byte elements whose first int is compared, 0x1a9633)
    CUtlVector<DACItemChoiceReward> m_vecPendingCombatItemChoiceRewards; // +0x0410 guess: name (str "Had %u pending combat item choice rewards during save"; same element destructor as m_vecItemChoiceRewards)
    // The end-of-round gold of the player by source. guess: names, from the CMsgPlayerCombatResult fields they fill
    // (CDACGameRules server.dll:0x1ba0b0..0x1ba137: has-bits 0x200 / 0x40 / 0x400 / 0x800 / 0x1000 = gold_from_streak /
    // gold_from_interest / gold_from_items / gold_from_round_bonus / gold_from_victory; their sum is total_gold);
    // computed by CDACPlayerState::PreCalculateEndOfRoundRewards (0x32ec80).
    int32_t m_nGoldFromStreak = 0;                  // +0x0428
    int32_t m_nGoldFromInterest = 0;                // +0x042c
    int32_t m_nRoundGoldCounter = 0;                // +0x0430 guess: name; not sent with the five others; game code adds to it (`add [player+0x430],eax`: 0x1c4b80, 0x1c55b0, 0x1c8194, 0x21a892)
    int32_t m_nGoldFromRoundBonus = 0;              // +0x0434
    int32_t m_nGoldFromItems = 0;                   // +0x0438
    int32_t m_nGoldFromVictory = 0;                 // +0x043c
    uint32_t m_unGoldQueued = 0;                    // +0x0440 schema
    // str "pPlayerState->m_pOpponentPlayerState == pOpponentPlayerState" (opponent_player_slot, 0x32b38a)
    CDACPlayerState* m_pOpponentPlayerState = nullptr;      // +0x0448
    const DAC_WaveData_t* m_pOpponentNeutralWave = nullptr; // +0x0450 guess: name (opponent_neutral_wave, 0x32b62e)
    const DAC_WaveData_t* m_pNextCombatOpponentNeutralWave = nullptr; // +0x0458 guess: name (next_combat_opponent_neutral_wave, 0x32b676)
    int32_t m_eCombatType = 0;                      // +0x0460 str "pPlayerState->m_pOpponentPlayerState->m_eCombatType == k_EDACCombatType_MirrorSource"
    ERoundCombatResult m_eCombatResult = (ERoundCombatResult)0; // +0x0464 guess: name (CMsgPublicPlayerState combat_result, 0x32ae09; passed to CDACPlayerWinsLosses::QueueChangeForCombat, 0x32ebcc)
    // guess: name. The type is proven by its values: CDACGameRules::RunGameStateMachine_Combat stores the combat
    // record's second result word here next to m_eCombatResult (server.dll:0x1b83ee) and gives the opponent the
    // home / away mirror image (jump table 0x1b848d: 0..3 <-> 4..7, 8 stays); constructed 8 = ERoundVictoryLevel_Draw;
    // CWellTrainedTalent heals on HomeDecisive (0) / HomeFlawless (2) (server.dll:0x351555).
    ERoundVictoryLevel m_eVictoryLevel = (ERoundVictoryLevel)8; // +0x0468
    int32_t m_nItemChangedOwnerNotifications = 0;   // +0x046c guess: name (zeroed with the notification ids, 0x1fdbbe)
    int32_t m_nPostCombatState = 0;                 // +0x0470 guess: name (zeroed by CDACGameRules 0x1ba295)
    CUtlVector<CMsgItemChangedOwner> m_vecItemChangedOwner; // +0x0478 guess: name (0x28-byte messages, notification_id cleared at 0x1fdbf0)
    int32_t m_ePlatform = 0;                        // +0x0490 guess: name (platform, 0x32b76c)
    CUtlVector<uint32_t> m_vecAccountIDs;           // +0x0498 guess: name (account ids of other players, find-or-add 0x1c5c61)
    bool m_bLobbyFlag = false;                      // +0x04b0 guess: name (copied from the lobby member, 0x1d1bd4)
    CMsgPlayerSignoutData_ChatStats m_ChatStats;    // +0x04b8 guess: name (RTTI of the vtable stored at 0x327898)
    int32_t m_eGrantsRewards = 0;                   // +0x04e0 guess: name (CMsgPrivatePlayerState grants_rewards, 0x32be2c)
    CUtlVector<CMsgPrivatePlayerState_Challenge> m_vecChallenges; // +0x04e8 guess: name (CMsgPrivatePlayerState challenges, 0x32be3f)
    int32_t m_nMMRChangeOverallMin;                 // +0x0500 schema (not set by the constructor; Init 0x328727..)
    int32_t m_nMMRChangeOverallMax;                 // +0x0504 schema
    int32_t m_nMMRChangeCurrentMin;                 // +0x0508 schema
    int32_t m_nMMRChangeCurrentMax;                 // +0x050c schema
    int32_t m_nTeamMMRChangeOverallMin;             // +0x0510 schema
    int32_t m_nTeamMMRChangeOverallMax;             // +0x0514 schema
    int32_t m_nTeamMMRChangeCurrentMin;             // +0x0518 schema
    int32_t m_nTeamMMRChangeCurrentMax;             // +0x051c schema
    int32_t m_nRollsThisTurn;                       // +0x0520 schema (not set by the constructor; Init 0x328788)
    // guess: name and existence. Four bytes between m_nRollsThisTurn and the statistics: the constructor leaves them
    // alone (the eight statistics are zeroed as four 8-byte stores from +0x528) and no function studied reads them;
    // either a member Init does not set or alignment of a statistics block.
    int32_t m_nRollsLastTurn;                       // +0x0524
    // guess: names (CMsgPublicPlayerState stat_prev_victory_* / stat_best_victory_*, 0x32bae0..0x32bb67)
    uint32_t m_unStatPrevVictoryDuration = 0;       // +0x0528
    uint32_t m_unStatPrevVictoryNetWorth = 0;       // +0x052c
    uint32_t m_unStatPrevVictoryRemainingHealthPercent = 0; // +0x0530
    uint32_t m_unStatPrevVictoryUnits = 0;          // +0x0534
    uint32_t m_unStatBestVictoryDuration = 0;       // +0x0538
    uint32_t m_unStatBestVictoryNetWorth = 0;       // +0x053c
    uint32_t m_unStatBestVictoryRemainingHealthPercent = 0; // +0x0540
    uint32_t m_unStatBestVictoryUnits = 0;          // +0x0544
    // guess: names. Four strings destroyed by ~CDACPlayerState (0x327b83..0x327bc2); the puzzle / tutorial game modes
    // fill them (server.dll:0x2131b5)
    CUtlString m_strScenario0;                      // +0x0548
    CUtlString m_strScenario1;                      // +0x0550
    CUtlString m_strScenario2;                      // +0x0558
    CUtlString m_strScenario3;                      // +0x0560
};
static_assert(offsetof(CDACPlayerState, m_vecPropState) == 0x20, "CDACPlayerState::m_vecPropState");
static_assert(offsetof(CDACPlayerState, m_pHealth) == 0x38, "CDACPlayerState::m_pHealth");
static_assert(offsetof(CDACPlayerState, m_pItemSlots) == 0x48, "CDACPlayerState::m_pItemSlots");
static_assert(offsetof(CDACPlayerState, m_nGold) == 0x58, "CDACPlayerState::m_nGold");
static_assert(offsetof(CDACPlayerState, m_vecUnits) == 0x70, "CDACPlayerState::m_vecUnits");
static_assert(offsetof(CDACPlayerState, m_vecShopUnits) == 0x88, "CDACPlayerState::m_vecShopUnits");
static_assert(offsetof(CDACPlayerState, m_vecTurboBuckets) == 0x158, "CDACPlayerState::m_vecTurboBuckets");
static_assert(offsetof(CDACPlayerState, m_nPartyIndex) == 0x1e0, "CDACPlayerState::m_nPartyIndex");
static_assert(offsetof(CDACPlayerState, m_pPlayerBot) == 0x1f0, "CDACPlayerState::m_pPlayerBot");
static_assert(offsetof(CDACPlayerState, m_vecItemChoiceRewards) == 0x220, "CDACPlayerState::m_vecItemChoiceRewards");
static_assert(offsetof(CDACPlayerState, m_vecCurrentRewardTiers) == 0x238, "CDACPlayerState::m_vecCurrentRewardTiers");
static_assert(offsetof(CDACPlayerState, m_vecTalentsSelected) == 0x268, "CDACPlayerState::m_vecTalentsSelected");
static_assert(offsetof(CDACPlayerState, m_vecTalents) == 0x280, "CDACPlayerState::m_vecTalents");
static_assert(offsetof(CDACPlayerState, m_mapPlayerSlotToWinLossRecord) == 0x2a0, "CDACPlayerState::m_mapPlayerSlotToWinLossRecord");
static_assert(offsetof(CDACPlayerState, m_unAccountID) == 0x2f8, "CDACPlayerState::m_unAccountID");
static_assert(offsetof(CDACPlayerState, m_unPrestigeLevel) == 0x314, "CDACPlayerState::m_unPrestigeLevel");
static_assert(offsetof(CDACPlayerState, m_nChangeNumber) == 0x340, "CDACPlayerState::m_nChangeNumber");
static_assert(offsetof(CDACPlayerState, m_strPersonaName) == 0x350, "CDACPlayerState::m_strPersonaName");
static_assert(offsetof(CDACPlayerState, m_nFinalPlace) == 0x364, "CDACPlayerState::m_nFinalPlace");
static_assert(offsetof(CDACPlayerState, m_vecUnderlordOfferings) == 0x36c, "CDACPlayerState::m_vecUnderlordOfferings");
static_assert(offsetof(CDACPlayerState, m_underlordLoadout) == 0x390, "CDACPlayerState::m_underlordLoadout");
static_assert(offsetof(CDACPlayerState, m_vecBoardSynergies) == 0x398, "CDACPlayerState::m_vecBoardSynergies");
static_assert(offsetof(CDACPlayerState, m_vecAllSynergies) == 0x3b0, "CDACPlayerState::m_vecAllSynergies");
static_assert(offsetof(CDACPlayerState, m_vecPendingCombatItemChoiceRewards) == 0x410, "CDACPlayerState::m_vecPendingCombatItemChoiceRewards");
static_assert(offsetof(CDACPlayerState, m_unGoldQueued) == 0x440, "CDACPlayerState::m_unGoldQueued");
static_assert(offsetof(CDACPlayerState, m_pOpponentPlayerState) == 0x448, "CDACPlayerState::m_pOpponentPlayerState");
static_assert(offsetof(CDACPlayerState, m_vecItemChangedOwner) == 0x478, "CDACPlayerState::m_vecItemChangedOwner");
static_assert(offsetof(CDACPlayerState, m_ChatStats) == 0x4b8, "CDACPlayerState::m_ChatStats");
static_assert(offsetof(CDACPlayerState, m_vecChallenges) == 0x4e8, "CDACPlayerState::m_vecChallenges");
static_assert(offsetof(CDACPlayerState, m_nMMRChangeOverallMin) == 0x500, "CDACPlayerState::m_nMMRChangeOverallMin");
static_assert(offsetof(CDACPlayerState, m_nRollsThisTurn) == 0x520, "CDACPlayerState::m_nRollsThisTurn");
static_assert(offsetof(CDACPlayerState, m_strScenario0) == 0x548, "CDACPlayerState::m_strScenario0");
static_assert(sizeof(CDACPlayerState) == 0x568, "CDACPlayerState size");

// src: mac552 server 0x5d6a50 (out of line there: remove the player's slot, assert it was linked, delete the component
//      when no player links to it any more); assert site server.dll:0xde6760 (dac_shareddefs.cpp line 1011, "bFound").
//      Expanded in ~CDACPlayerState (server.dll:0x327a37..0x327b69) and the game-mode callers.
inline void CDACPlayerLinkableComponent::UnlinkParent(CDACPlayerState* pPlayer)
{
    PlayerSlot_t unPlayerSlot{ pPlayer->m_unPlayerSlot };
    bool bFound = m_vecParentPlayerSlots.FindAndFastRemove(unPlayerSlot);
    AssertAt(bFound, DAC_SHAREDDEFS_FILE, 1011);
    if (m_vecParentPlayerSlots.IsEmpty())
        delete this;
}

inline void CDACPlayerState::TakeDamage(int nDamageAmount, int nFlags)
{
    AssertAt(nDamageAmount >= 0, DAC_SHAREDDEFS_FILE, 1857);
    if (nDamageAmount <= 0)
        return;

    m_pHealth->ChangeHealth(-nDamageAmount, nFlags);
}

inline void CDACPlayerState::GainHealth(int nHealAmount, int nFlags)
{
    AssertAt(nHealAmount > 0, DAC_SHAREDDEFS_FILE, 1867);
    if (nHealAmount <= 0)
        return;

    m_pHealth->ChangeHealth(nHealAmount, nFlags);
}

inline void CDACPlayerState::RemoveUnit(CDACUnitState* pUnit, bool bDelete)
{
    if (!pUnit)
        return;

    if (pUnit->m_pUnitDef->m_bIsUnderlord) {
        m_vecTalents.PurgeAndDeleteElements();
        m_vecTalentsSelected.RemoveAll();
        m_underlordLoadout.m_Underlord = UnderlordID_t();
        m_underlordLoadout.m_nBuildIndex = -1;
    }

    m_pItemSlots->ClearAssignmentsForUnit(pUnit->m_nEntIndex, false);

    bool bFound = false;
    for (int i = 0; i < m_vecUnits.Count(); i++) {
        if (m_vecUnits[i] == pUnit) {
            m_vecUnits.Remove(i);
            if (bDelete)
                delete pUnit;
            bFound = true;
            break;
        }
    }
    AssertAt(bFound, DAC_SHAREDDEFS_FILE, 2510);

    CollectSynergies(m_vecBoardSynergies, false);
    CollectSynergies(m_vecAllSynergies, true);
    FUN_32db30();
}

inline CDACUnitState* CDACPlayerState::FindUnitByEntIndex(int nEntIndex) const
{
    for (int i = 0; i < m_vecUnits.Count(); i++) {
        if (m_vecUnits[i]->m_nEntIndex == nEntIndex)
            return m_vecUnits[i];
    }
    return nullptr;
}

struct CDACPlayerStateList {
    int32_t m_Size;
    CDACPlayerState** m_ppElements;
    int32_t Count() const { return m_Size; }
    CDACPlayerState* operator[](int32_t i) const { return m_ppElements[i]; }
};

struct CDACGameRulesGMView {
    uint8_t m_aRulesPrefix[0xb69];
    bool m_bIsTestMode; // +0xb69
};
static_assert(offsetof(CDACGameRulesGMView, m_bIsTestMode) == 0xb69, "m_bIsTestMode");
extern CDACGameRulesGMView* g_pDACGameRulesGM; // src: server.dll:0x12b5fc0

// src: str - host.dll:0x1b92c0 reads rounds from the streetfight definitions.
#include "dac_streetfight_def.h" // DACStreetfightRound, CDACStreetfightDef

#include "dac_game_manager.h" // IDACGameManager, g_pDACGameManager

struct CDACStreetfightSettings {
    uint8_t m_aMsgFields[0x2c];
    uint32_t m_unStreetfightID; // +0x2c
    uint32_t m_unPrestigeLevel; // +0x30
};
static_assert(offsetof(CDACStreetfightSettings, m_unStreetfightID) == 0x2c, "m_unStreetfightID");
static_assert(offsetof(CDACStreetfightSettings, m_unPrestigeLevel) == 0x30, "m_unPrestigeLevel");
extern CDACStreetfightSettings g_DefaultStreetfightSettings; // src: server.dll:0x1264e70

struct CDACGameModeSettingsMsg {
    uint64_t m_aProtoPrefix[3];
    union {
        uint32_t m_unPuzzleID;
        CDACStreetfightSettings* m_pStreetfightSettings;
    }; // +0x18
    int32_t m_eSettingsCase; // +0x20 (1 = puzzle_id, 4 = streetfight_settings)

    bool has_puzzle_id() const { return m_eSettingsCase == 1; }
    bool has_streetfight_settings() const { return m_eSettingsCase == 4; }
    const CDACStreetfightSettings& streetfight_settings() const {
        return has_streetfight_settings() ? *m_pStreetfightSettings : g_DefaultStreetfightSettings;
    }
};
static_assert(offsetof(CDACGameModeSettingsMsg, m_eSettingsCase) == 0x20, "m_eSettingsCase");

// ---- CDACGameConstants (schema server.dll.json: sizeof 0x98, 13 fields; str "DACGameConstants is being called before
//      the actual game constants have been initialized. ...", "CDACGameConstants::GetMinimumTotalExperienceForLevel") ----
struct TierChancePerHeroRank; // five floats (schema class ops source work/src/server.dll/0x0b8040_GameStructs_SchemaClassOps.cpp)
struct CDACGameConstants {
    // guess: name. The level a total experience gives: the number of leading table entries it covers (expanded with a
    // total of 0 in the CDACPlayerLevel constructor, server.dll:0x3286ea..0x328710).
    int GetLevelForTotalExperience(int nTotalExperience) const
    {
        int nLevel = 0;
        for (int nExperience : m_vecPlayerExperienceTable) {
            if (nExperience > nTotalExperience)
                break;
            nLevel++;
        }
        return nLevel;
    }

    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xb5af0 (1727 B). guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext);       // server.dll:0xb61b0 (898 B). guess: name

    CDACGameModeSettingsMsg m_msgGameModeSettings;               // +0x00 schema
    CUtlVector<int32_t> m_vecPlayerExperienceTable;              // +0x28 schema; int elements (CDACPlayerLevel constructor, server.dll:0x328700)
    CUtlVector<TierChancePerHeroRank> m_vecUnitTierOddsTable;    // +0x40 schema; guess: the element type
    int32_t m_nExperiencePurchaseGoldCost;                       // +0x58 schema
    int32_t m_nExperiencePurchaseAmount;                         // +0x5c schema
    int32_t m_nMaxInterestGoldAmount;                            // +0x60 schema
    int32_t m_nInterestGoldDivisor;                              // +0x64 schema
    bool m_bDoesWinMatterForItemRewards;                         // +0x68 schema
    bool m_bHasNeutralRounds;                                    // +0x69 schema
    CUtlVector<int32_t> m_vecLootRoundNumbers;                   // +0x70 schema; guess: the element type
    int32_t m_nUnderlordSelectionRound;                          // +0x88 schema
    float m_flKillMultiplier;                                    // +0x8c schema
    uint32_t m_unPresitgeLevel;                                  // +0x90 schema (the misspelling is the schema name)
};
static_assert(offsetof(CDACGameConstants, m_vecPlayerExperienceTable) == 0x28, "CDACGameConstants::m_vecPlayerExperienceTable");
static_assert(sizeof(CDACGameConstants) == 0x98, "CDACGameConstants size");
// The active constants; asserts when they are not initialised yet (server.dll:0x1a34e0). guess: name, from the assert text.
const CDACGameConstants* DACGameConstants();
extern ConVar* g_pConVar_RollsPerTurn; // src: server.dll:0x1271e28 guess: name; CDACPlayerState::Init copies its value into m_nRollsThisTurn (0x328777)

extern uint32_t g_rtDACServerTime;                    // src: server.dll:0x1253e7c
extern ConVar* g_pConVar_MaxCombatRoundDuration;      // src: server.dll:0x1273148
extern ConVar* g_pConVar_ForceNeutralWave;           // src: server.dll:0x1272d58 guess: name; when > 0 it replaces the round number in the wave lookup of 0x210390

// ---- Puzzle rule & constraint structures ----
struct CDACPuzzleConstraint {
    uint64_t m_nConstraintPrefix; // +0x00
    int32_t m_nDurationSeconds;   // +0x08
};
static_assert(offsetof(CDACPuzzleConstraint, m_nDurationSeconds) == 0x08, "m_nDurationSeconds");

struct CDACPuzzleRule {
    uint64_t m_aRulePrefix[3];              // +0x00..+0x18
    int32_t m_nConstraintsCount;            // +0x18
    int32_t m_nConstraintsAlloc;            // +0x1c
    CDACPuzzleConstraint* m_pConstraints;   // +0x20
    uint32_t m_nRuleField28;                // +0x28
    int32_t m_eRuleType;                    // +0x2c
    uint64_t m_nRuleField30;                // +0x30

    int32_t constraints_size() const { return m_nConstraintsCount; }
};
static_assert(offsetof(CDACPuzzleRule, m_nConstraintsCount) == 0x18, "m_nConstraintsCount");
static_assert(offsetof(CDACPuzzleRule, m_pConstraints) == 0x20, "m_pConstraints");
static_assert(offsetof(CDACPuzzleRule, m_eRuleType) == 0x2c, "m_eRuleType");
static_assert(sizeof(CDACPuzzleRule) == 0x38, "CDACPuzzleRule size");

// ---- CDACGameMode (schema server.dll.json: sizeof 0x10, 2 fields) ----
class CKV3TransferSaveContext; // src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::KV3TransferPreSave(CKV3TransferSaveContext *) const"

// RTTI .?AVCDACGameMode@@ vtable server.dll:0xd20858, 96 slots (subclasses CDAC_GM_Normal/Duos/Streetfight have 99).
// Slot order from the vtable (map section 1.4): 0 Schema_DynamicBinding, 1 SaveToKV3, 2 LoadFromKV3, 3 destructor.
// Unk_<n>: no name evidence yet (shared return-constant stubs or _purecall in the base); signatures only where a
// body or caller shows them. Reached as CDACGameRules::m_pGameMode (+0xb58, server_dac_gamerules_w20.h).
class CDACGameMode {
public:
    virtual void* Schema_DynamicBinding(); // slot 0 (+0x0) slot 0: returns the class schema binding (0xc8cf0 -> 0xbd9e10, binding 0x1140840)
    virtual void SaveToKV3(CKV3TransferSaveContext* pCtx); // slot 1 (+0x8) 0x1a3e60, a jump to KV3TransferSave
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0x1a3e70 (316 B), not virtual. guess: name
    virtual void LoadFromKV3(CKV3TransferLoadContext* pCtx); // slot 2 (+0x10) slot 2 0x1a3fb0 (recorded); Sandbox 0x2181b0
    virtual ~CDACGameMode();                                   // slot 3 (+0x18) scalar deleting dtor 0xc8e90
    virtual int32_t GetGameMode(); // slot 4 (+0x20) EDACGameMode: Normal 1, Duos 3, Classic 11 (base _purecall)
    virtual bool AreThreeStarAbilitiesEnabled(); // slot 5 (+0x28) guess: name; true, false in Tutorial/Streetfight/Puzzle; gates the *_3star effects (Hobgen_Passive 0xc9676 rank >= 3 && slot 5)
    virtual void Unk_6(); // slot 6 (+0x30)
    virtual int32_t GetStartingHealth(); // guess: name (CDACPlayerState::Init gives it to the new CDACPlayerHealth as health and maximum health, server.dll:0x328584) slot 7 (+0x38) Normal/Classic/Duos return a ConVar m_nValue (ConVar* 0x1272728 / 0x1272608), Tutorial/Sandbox/Puzzle 100
    virtual void Unk_8(); // slot 8 (+0x40)
    virtual void Unk_9(); // slot 9 (+0x48)
    virtual void Unk_10(); // slot 10 (+0x50)
    virtual void Unk_11(); // slot 11 (+0x58)
    virtual void Unk_12(); // slot 12 (+0x60)
    virtual bool GetFreeFirstReroll(); // guess: name (Init stores the result in m_bFreeFirstReroll, server.dll:0x3287af) slot 13 (+0x68)
    virtual void Unk_14(); // slot 14 (+0x70)
    virtual int32_t GetStartingGold(); // guess: name (Init stores the result in m_nGold, server.dll:0x328798) slot 15 (+0x78)
    virtual void Unk_16(); // slot 16 (+0x80)
    virtual void Unk_17(); // slot 17 (+0x88)
    virtual void Unk_18(); // slot 18 (+0x90)
    virtual int32_t GetUnitLimit(CDACPlayerState* pPlayer); // slot 19 (+0x98) guess: name; Normal: clamp(level + CDACPlayerState::m_nUnitLimitBonus (+0x1fc), 3, bonus + 10), Classic min 1, base -1
    virtual void Unk_20(); // slot 20 (+0xa0)
    virtual void Unk_21(); // slot 21 (+0xa8)
    virtual void Unk_22(); // slot 22 (+0xb0)
    virtual void ApplyPrestigeDamage(CDAC_NPC* pUnit); // slot 23 (+0xb8), src: guess - Streetfight modifies bot unit damage
    virtual void Unk_24(); // slot 24 (+0xc0)
    virtual bool GetGameModeForceRewards(); // slot 25 (+0xc8) guess: name; returns m_bGameModeForceRewards (schema +0x0c)
    virtual void Unk_26(); // slot 26 (+0xd0)
    virtual bool StartNewGame(const CUtlVector<CDACPlayerState*>& vecPlayerStates); // slot 27 (+0xd8) str "CDAC_GM_TechPrototypeA::StartNewGame" / "CDAC_GM_Tutorial::StartNewGame"
    virtual bool ShouldRecordPublicPostMatchStats(); // slot 28 (+0xe0) guess: name; called by CDACGameRules::UpdatePublicPostMatchStats (server.dll:0x1c2430)
    virtual const char* GetAutosaveFileName(); // slot 29 (+0xe8) guess: name; returns "saves/autosave.kv3" (3 overrides)
    virtual void OnSaveGameLoaded(); // slot 30 (+0xf0) str "CDAC_GM_Sandbox::OnSaveGameLoaded"; empty in the base (0x95180); Sandbox 0x216bc0, Tutorial 0x21f840, Puzzle 0x213990, Duos 0x1d86e0 re-resolve their player-state pointers from the saved slots
    virtual void Unk_31(); // slot 31 (+0xf8)
    virtual void Unk_32(); // slot 32 (+0x100)
    virtual bool Unk_33(); // slot 33 (+0x108) true for Normal/Duos/Classic, false for Tutorial/Sandbox/Puzzle
    virtual void Unk_34(); // slot 34 (+0x110)
    // slot 35 (+0x118) src: mac552 __PRETTY_FUNCTION__ "virtual void CDAC_GM_Puzzle::CalculateCombatAssignments(CUtlVector<const
    // CDACPlayerState *>, CUtlVector<DACCombatAssignment_t> *)" (same for Sandbox, Tutorial, Duos); parameter names: the
    // first from the assert texts ("vecActivePlayers.Count() == 2"), the second a guess.
    virtual void CalculateCombatAssignments(CUtlVector<const CDACPlayerState*> vecActivePlayers, CUtlVector<DACCombatAssignment_t>* pvecCombatAssignments);
    virtual void Unk_36(); // slot 36 (+0x120)
    virtual void Unk_37(); // slot 37 (+0x128)
    virtual void ResetPlayer(CDACPlayerState* pPlayer); // slot 38 (+0x130) guess: name; pure in the base; Sandbox 0x2177c0 / Puzzle 0x214fa0 / Tutorial 0x21fd60 clear the player's talents and board state
    virtual void ResetPlayers(); // slot 39 (+0x138) guess: name; Sandbox 0x217900 calls slot 38 for its human and enemy player states
    virtual void Unk_40(); // slot 40 (+0x140)
    virtual bool GetShopOverride(CDACPlayerState* pPlayer); // slot 41 (+0x148) guess: name; base returns false; Tutorial 0x21ff10 replaces the player's shop units from m_pShopOverride
    virtual void GetItemChoiceOverride(DACItemChoiceReward* pReward); // slot 42 (+0x150) guess: name; empty in the base; Tutorial 0x220190 replaces the offered choices by its scripted ones
    virtual int32_t Unk_43(); // slot 43 (+0x158) returns 3; Tutorial/Turbo/Streetfight 2
    virtual int32_t Unk_44(); // slot 44 (+0x160) returns 3
    virtual int32_t GetRoundBonusGold(CDACPlayerState* pPlayer, int nRound); // slot 45 (+0x168) guess: name and parameter names; CDACPlayerState::PreCalculateEndOfRoundRewards stores the result as the round-bonus gold (server.dll:0x32ecb3)
    virtual void UpdateBotBoardForNextRound(CDACPlayerState* pPlayer, int nRound); // slot 46 (+0x170)
    virtual void Unk_47(); // slot 47 (+0x178)
    virtual int32_t GetRoundConfig(bool bNeutralWave, int32_t nRoundA, int32_t nRoundB); // slot 48 (+0x180) frozen name (0xc8d30: first argument is tested as a bool)
    virtual void Unk_49(); // slot 49 (+0x188)
    virtual void Unk_50(); // slot 50 (+0x190)
    virtual void Unk_51(); // slot 51 (+0x198)
    virtual void Unk_52(); // slot 52 (+0x1a0)
    virtual bool DoesGameMeetModeEndCriteria() const; // slot 53 (+0x1a8) guess: name; CDACGameRules::DoesGameMeetEndCriteria (0x1ab634) logs "game mode criteria" when it returns true
    virtual void Unk_54(); // slot 54 (+0x1b0)
    virtual void Unk_55(); // slot 55 (+0x1b8)
    virtual void Unk_56(); // slot 56 (+0x1c0)
    virtual void Unk_57(); // slot 57 (+0x1c8)
    virtual void Unk_58(); // slot 58 (+0x1d0)
    virtual bool GrantsVictoryGold();  // slot 59 (+0x1d8) guess: name; a home win is worth one gold when true (server.dll:0x32ee6a)
    virtual bool GrantsStreakGold();   // slot 60 (+0x1e0) guess: name; win / loss streaks of three or more pay gold when true (0x32ed68, 0x32ee06)
    virtual bool GrantsInterestGold(); // slot 61 (+0x1e8) guess: name; interest is computed when true (0x32ee8f)
    virtual void Unk_62(); // slot 62 (+0x1f0)
    virtual void Unk_63(); // slot 63 (+0x1f8)
    virtual void Unk_64(); // slot 64 (+0x200)
    virtual void Unk_65(); // slot 65 (+0x208)
    virtual void Unk_66(); // slot 66 (+0x210)
    virtual void Unk_67(); // slot 67 (+0x218)
    virtual void Unk_68(); // slot 68 (+0x220)
    virtual void Unk_69(); // slot 69 (+0x228)
    virtual void Unk_70(); // slot 70 (+0x230)
    // Slots 71 to 76 return one ConVar each (server.dll:0x1a3e00..0x1a3e50); guess: names, from the ConVar names.
    virtual float GetUnitChangeDuration();     // slot 71 (+0x238), dac_extra_damage_timer; server.dll:0x2c14b0 starts a countdown with it
    virtual float GetExtraDamageAmount();      // slot 72 (+0x240), dac_extra_damage_amount
    virtual float GetExtraDamageBias();        // slot 73 (+0x248), dac_extra_damage_bias
    virtual float GetHealthMod();              // slot 74 (+0x250), dac_health_mod
    virtual float GetHealDampening();          // slot 75 (+0x258), dac_heal_dampening
    virtual float GetHealDampeningBias();      // slot 76 (+0x260), dac_heal_dampening_bias
    float GetUnitChangePenaltyScale() { return GetHealDampening(); }
    float GetUnitChangeBias() { return GetHealDampeningBias(); }
    // slot 77 (+0x268) guess: name and parameter. Duos 0x1dc1d0 removes from the list every player whose partner is not
    // in it (GetPartner, HasElement, Remove).
    virtual void FilterPlayerList(CUtlVector<const CDACPlayerState*>& vecPlayers);
    virtual void Unk_78(); // slot 78 (+0x270)
    virtual void CollectPrivatePlayerState(const CDACPlayerState* pPlayerState, CMsgPrivatePlayerState* pMsg); // slot 79 (+0x278) guess: name; base empty, Turbo 0x21e9c0 adds the shop offerings to the message
    virtual void Unk_80(); // slot 80 (+0x280)
    virtual void Unk_81(); // slot 81 (+0x288)
    virtual void Unk_82(); // slot 82 (+0x290)
    virtual void Unk_83(); // slot 83 (+0x298)
    virtual CUtlVector<int32_t> GetPlayerExperienceTable();   // slot 84 (+0x2a0) guess: name, from the CDACGameConstants field that server.dll:0x1a3aa0 fills with it; pure in the shipped base (as 85..87)
    virtual CUtlVector<TierChancePerHeroRank> GetUnitTierOddsTable(); // slot 85 (+0x2a8) guess: name, from the CDACGameConstants field that server.dll:0x1a3aa0 fills with it
    virtual int32_t GetExperiencePurchaseGoldCost(); // slot 86 (+0x2b0) guess: name, from the CDACGameConstants field that server.dll:0x1a3aa0 fills with it
    virtual int32_t GetExperiencePurchaseAmount();   // slot 87 (+0x2b8) guess: name, from the CDACGameConstants field that server.dll:0x1a3aa0 fills with it
    virtual int32_t GetMaxInterestGoldAmount(); // slot 88 (+0x2c0) returns 3; Classic 5. guess: name (CDACGameConstants::m_nMaxInterestGoldAmount; the cap of the interest, server.dll:0x32eeec)
    virtual int32_t GetInterestGoldDivisor();   // slot 89 (+0x2c8) returns 10. guess: name (CDACGameConstants::m_nInterestGoldDivisor; divides the player's gold, 0x32ef05)
    virtual bool DoesWinMatterForItemRewards(); // slot 90 (+0x2d0) guess: name, from the CDACGameConstants field that server.dll:0x1a3aa0 fills with it; base false, Classic true
    virtual bool HasNeutralRounds(); // slot 91 (+0x2d8) guess: name; base returns false (0x95290), Classic true (0x951f0); first gate of CDAC_GM_Normal::CalculateNeutralCombatAssignments 0x210390
    virtual CUtlVector<int32_t> GetLootRoundNumbers(); // slot 92 (+0x2e0) guess: name, from the CDACGameConstants field that server.dll:0x1a3aa0 fills with it
    virtual int32_t GetUnderlordSelectionRound();  // slot 93 (+0x2e8) guess: name, from the CDACGameConstants field that server.dll:0x1a3aa0 fills with it; base -1
    virtual float GetKillMultiplier(); // slot 94 (+0x2f0) guess: name, from the CDACGameConstants field that server.dll:0x1a3aa0 fills with it; returns 1.0f; Classic 0.75f, Turbo/Streetfight 4.0f
    virtual uint32_t GetPrestigeLevel(); // slot 95 (+0x2f8) guess: name, from the CDACGameConstants field that server.dll:0x1a3aa0 fills with it (schema m_unPresitgeLevel); base 0


    int32_t m_nGameModeStateUpdateNumber; // +0x08
    bool m_bGameModeForceRewards;         // +0x0c
};
static_assert(offsetof(CDACGameMode, m_nGameModeStateUpdateNumber) == 0x08, "m_nGameModeStateUpdateNumber");
static_assert(offsetof(CDACGameMode, m_bGameModeForceRewards) == 0x0c, "m_bGameModeForceRewards");
static_assert(sizeof(CDACGameMode) == 0x10, "CDACGameMode size");

// ---- CDAC_GM_Normal (schema server.dll.json: sizeof 0x98, 5 fields) ----
class CDAC_GM_Normal : public CDACGameMode {
public:
    virtual bool IsNeutralRound(); // slot 96 (+0x300) guess: name; Normal 0x210000 (round > 3 and a ConVar set), Classic true, Turbo / Streetfight false
    virtual bool Unk_97();         // slot 97 (+0x308) 0x210030: returns a ConVar's m_nValue != 0
    virtual void Unk_98();         // slot 98 (+0x310) 0x95180: empty body

    // guess: name. Fills one neutral-wave assignment per player when the round is a neutral round; the result is stored
    // in m_bRoundIsNeutralFight by CalculateCombatAssignments (Normal 0x2107ba, Duos 0x1da528).
    bool CalculateNeutralCombatAssignments(const CUtlVector<CDACPlayerState*>& vecPlayers, CUtlVector<DACCombatAssignment_t>& vecAssignments); // server.dll:0x210390 (432 B)

    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0x2121c0 (610 B). guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext);       // server.dll:0x212430 (708 B). guess: name

    PlayerSlot_t m_nLastOddPlayerSlot;                             // +0x10 schema; one byte, read at server.dll:0x212243
    CUtlVectorRaw m_vecOddPlayerSlots;                             // +0x18..+0x30
    CUtlHashMapLarge<PlayerSlot_t, PlayerSlot_t> m_mapPlayerSlotToPreviousPlayerOpponentSlot; // +0x30..+0x88 schema; nodes of server.dll:0x22cfe0
    int32_t m_nNextFinalPlace;                                     // +0x88
    uint32_t m_rtGameStartTime;                                    // +0x8c
    bool m_bRoundIsNeutralFight;                                   // +0x90
};
static_assert(offsetof(CDAC_GM_Normal, m_nNextFinalPlace) == 0x88, "m_nNextFinalPlace");
static_assert(sizeof(CDAC_GM_Normal) == 0x98, "CDAC_GM_Normal size");

// ---- CDAC_GM_Turbo (schema server.dll.json: sizeof 0x98, 0 fields) ----
class CDAC_GM_Turbo : public CDAC_GM_Normal {
public:
    void CollectPrivatePlayerState(const CDACPlayerState* pPlayerState, CMsgPrivatePlayerState* pMsg) override; // server.dll:0x21e9c0, slot 79
};
static_assert(sizeof(CDAC_GM_Turbo) == 0x98, "CDAC_GM_Turbo size");

// src: mac552 __PRETTY_FUNCTION__ "PlayerSlotPair_t CDAC_GM_Duos::GetPlayerSlotsForLobbyTeam(EDACLobbyTeam) const".
// The lobby team is the protobuf enum of dac_gcmessages (int sized); the pair is the two-byte value of the map
// m_mapLobbyTeamToPlayerSlotPair (12-byte nodes: key +0, pair +4, link +8; server.dll:0x1d8a92 copies it as one
// word into the caller's return slot).
enum EDACLobbyTeam : int;
struct PlayerSlotPair_t {
    PlayerSlot_t m_unPlayerSlot1; // +0x00 guess: member names
    PlayerSlot_t m_unPlayerSlot2; // +0x01
};
static_assert(sizeof(PlayerSlotPair_t) == 2, "PlayerSlotPair_t size");

// ---- CDAC_GM_Duos (schema server.dll.json: sizeof 0x328, 6 fields) ----
class CDAC_GM_Duos : public CDAC_GM_Normal {
public:
    // src: mac552 __PRETTY_FUNCTION__ "const CDACPlayerState *CDAC_GM_Duos::GetPartner(const CDACPlayerState *) const";
    //      str "CDAC_GM_Duos::GetPartner", "iMap != m_mapPlayerStateToPartnerPlayerState.InvalidIndex()" (server.dll:0x1d8ab0, 322 B)
    const CDACPlayerState* GetPartner(const CDACPlayerState* pPlayerState) const;
    // The same address under the earlier guessed name and signature; kept only for the recorded callers in
    // work/src/server.dll/0x1d8eb0_CDAC_GameModes.cpp (to be moved to GetPartner).
    CDACPlayerState* GetPartnerPlayerState(CDACPlayerState* pPlayer); // src: server.dll:0x1d8ab0

    // src: mac552 __PRETTY_FUNCTION__ (above); str "CDAC_GM_Duos::GetPlayerSlotsForLobbyTeam",
    //      "iMap != m_mapLobbyTeamToPlayerSlotPair.InvalidIndex()" (server.dll:0x1d8960, 327 B)
    PlayerSlotPair_t GetPlayerSlotsForLobbyTeam(EDACLobbyTeam eLobbyTeam) const;
    void FilterPlayerList(CUtlVector<const CDACPlayerState*>& vecPlayers) override; // server.dll:0x1dc1d0 (210 B), slot 77

    int32_t AssignFinalPlace(CDACPlayerState* pPlayer);               // server.dll:0x1d8eb0 (45 B)
    bool FilterTakeCombatDamage(CDACPlayerState* pPlayer);            // server.dll:0x1dbbe0 (134 B)
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0x20f970 (470 B). guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext);       // server.dll:0x20fb60 (769 B). guess: name
    CDAC_IntVector GetXPTable();                                      // server.dll:0x1d7e50 (248 B)

    bool DoesGameMeetModeEndCriteria() const override; // server.dll:0x1dc160 (107 B), slot 53
    void OnSaveGameLoaded() override; // server.dll:0x1d86e0 (528 B), slot 30

    // src: str "playerStatePair.first && playerStatePair.second" and "!m_mapLobbyTeamToPlayerStatePair.Count()"
    // (OnSaveGameLoaded, server.dll:0x1d86e9, 0x1d87e0). Each pointer is also a key in the partner map.
    using PlayerStatePair_t = std::pair<const CDACPlayerState*, const CDACPlayerState*>;
    CUtlHashMapLarge<EDACLobbyTeam, PlayerStatePair_t> m_mapLobbyTeamToPlayerStatePair; // +0x98..+0xf0
    CUtlHashMapLarge<EDACLobbyTeam, PlayerSlotPair_t> m_mapLobbyTeamToPlayerSlotPair; // +0xf0..+0x148 schema name; GetPlayerSlotsForLobbyTeam server.dll:0x1d8977..
    CUtlHashMapLarge<PlayerSlot_t, EDACLobbyTeam> m_mapPlayerSlotToLobbyTeam; // +0x148..+0x1a0 schema; nodes of server.dll:0x22eec0
    // src: assert text "iMap != m_mapPlayerStateToPartnerPlayerState.InvalidIndex()"; not a schema field. Map read by
    //      GetPartner server.dll:0x1d8ac9.. (count +0x1a0, buckets +0x1a8, bit words +0x1c0, nodes +0x1d0 with 0x18-byte
    //      nodes: key +0, partner +8, link +0x10; m_cElements +0x1e4)
    CUtlHashMapLarge<const CDACPlayerState*, const CDACPlayerState*> m_mapPlayerStateToPartnerPlayerState; // +0x1a0..+0x1f8
    uint8_t m_aAfterPartnerMap[32];                        // +0x1f8..+0x218 // RULE-EXCEPTION: filler-member, 32 bytes between the partner map and the schema field m_vecLastCombatPairings; no reader studied yet
    // src: RTTI CSchemaUtlVectorManipulator<CUtlVector<CUtlPair<EDACLobbyTeam, EDACLobbyTeam>>>
    using CombatPairing_t = CUtlPair<EDACLobbyTeam, EDACLobbyTeam>; // guess: name
    CUtlVector<CombatPairing_t> m_vecLastCombatPairings;                // +0x218..+0x230 schema
    CUtlVector<CombatPairing_t> m_vecSecondLastCombatPairings;          // +0x230..+0x248 schema
    uint8_t m_aAfterSecondLastCombatPairings[88];                       // +0x248..+0x2a0 // RULE-EXCEPTION: filler-member, 88 bytes the schema leaves between the two fields; no reader studied yet
    CUtlHashMapLarge<CombatPairing_t, EDACLobbyTeam> m_mapCombatPairingToLastHomeTeam; // +0x2a0..+0x2f8 schema; nodes of server.dll:0x22f0b0
    uint8_t m_aAfterCombatPairingMap[48];                               // +0x2f8..+0x328 // RULE-EXCEPTION: filler-member, 48 bytes after the last schema field; no reader studied yet
};
static_assert(sizeof(CDAC_GM_Duos) == 0x328, "CDAC_GM_Duos size");

// ---- CDAC_GM_Puzzle (schema server.dll.json: sizeof 0x80, 6 fields) ----
class CDAC_GM_Puzzle : public CDACGameMode {
public:
    void OnSaveGameLoaded() override; // server.dll:0x213990 (48 B), slot 30: asserts (str "CDAC_GM_Puzzle::OnSaveGameLoaded")
    void ResetPlayer(CDACPlayerState* pPlayer) override; // server.dll:0x214fa0 (314 B), slot 38
    void CalculateCombatAssignments(CUtlVector<const CDACPlayerState*> vecActivePlayers, CUtlVector<DACCombatAssignment_t>* pvecCombatAssignments) override; // server.dll:0x214530 (584 B), slot 35
    float GetMaxCombatRoundDuration();                                          // server.dll:0x213e40 (144 B)
    bool InitializeConstants(const CDACGameModeSettingsMsg& msgGameModeSettings); // server.dll:0x212a10 (171 B)
    int EvaluateRuleValue(int eRule) const;                                     // server.dll:0x213ed0 guess: name; the current value of a puzzle rule
    CDAC_IntVector GetAvailableRounds();                                        // server.dll:0x0c8d60 (273 B)
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0x2161c0 (583 B). guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext);       // server.dll:0x216420 (590 B). guess: name

    bool m_bUnclaimedChallenge;              // +0x10
    uint8_t m_aUnclaimedAlign[15];           // +0x11..+0x20
    void* m_pPuzzleDef;                      // +0x20
    uint8_t m_unHumanPlayerSlot;             // +0x28
    const CDACPlayerState* m_pHumanPlayer;   // +0x30 searched in the active-player list (CalculateCombatAssignments 0x21457f)
    uint8_t m_unEnemyPlayerSlot;             // +0x38
    const CDACPlayerState* m_pEnemyPlayer;   // +0x40
    int32_t m_nRuleCount;                    // +0x48
    CDACPuzzleRule* m_pRules;                // +0x50
    uint64_t m_aPuzzleExtra[5];              // +0x58..+0x80
};
static_assert(offsetof(CDAC_GM_Puzzle, m_pPuzzleDef) == 0x20, "Puzzle::m_pPuzzleDef");
static_assert(offsetof(CDAC_GM_Puzzle, m_nRuleCount) == 0x48, "Puzzle::m_nRuleCount");
static_assert(offsetof(CDAC_GM_Puzzle, m_pRules) == 0x50, "Puzzle::m_pRules");
static_assert(sizeof(CDAC_GM_Puzzle) == 0x80, "CDAC_GM_Puzzle size");

// ---- CDAC_GM_Sandbox (schema server.dll.json: sizeof 0x30, 4 fields) ----
class CDAC_GM_Sandbox : public CDACGameMode {
public:
    virtual void LoadFromKV3(CKV3TransferLoadContext* pCtx) override; // server.dll:0x2181b0 (261 B), slot 2
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0x218060 (326 B). guess: name
    void ResetPlayer(CDACPlayerState* pPlayer) override;           // server.dll:0x2177c0 (307 B), slot 38
    void ResetPlayers() override;                                  // server.dll:0x217900 (172 B), slot 39
    void OnSaveGameLoaded() override;                              // server.dll:0x216bc0 (243 B), slot 30
    void CalculateCombatAssignments(CUtlVector<const CDACPlayerState*> vecActivePlayers, CUtlVector<DACCombatAssignment_t>* pvecCombatAssignments) override; // server.dll:0x216dc0 (584 B), slot 35

    uint8_t m_unHumanPlayerSlot;             // +0x10
    CDACPlayerState* m_pHumanPlayer;         // +0x18
    uint8_t m_unEnemyPlayerSlot;             // +0x20
    CDACPlayerState* m_pEnemyPlayer;         // +0x28
};
static_assert(offsetof(CDAC_GM_Sandbox, m_pHumanPlayer) == 0x18, "Sandbox::m_pHumanPlayer");
static_assert(offsetof(CDAC_GM_Sandbox, m_pEnemyPlayer) == 0x28, "Sandbox::m_pEnemyPlayer");
static_assert(sizeof(CDAC_GM_Sandbox) == 0x30, "CDAC_GM_Sandbox size");

// ---- CDAC_GM_Tutorial (schema server.dll.json: sizeof 0x48, 4 fields; RTTI .?AVCDAC_GM_Tutorial@@) ----
class CDAC_GM_Tutorial : public CDACGameMode {
public:
    void ResetPlayer(CDACPlayerState* pPlayer) override; // server.dll:0x21fd60 (323 B), slot 38
    bool GetShopOverride(CDACPlayerState* pPlayer) override; // server.dll:0x21ff10 (637 B), slot 41
    void GetItemChoiceOverride(DACItemChoiceReward* pReward) override; // server.dll:0x220190 (427 B), slot 42
    void OnSaveGameLoaded() override;                                  // server.dll:0x21f840 (48 B), slot 30: asserts (str "CDAC_GM_Tutorial::OnSaveGameLoaded")
    void CalculateCombatAssignments(CUtlVector<const CDACPlayerState*> vecActivePlayers, CUtlVector<DACCombatAssignment_t>* pvecCombatAssignments) override; // server.dll:0x21fb00 (584 B), slot 35

    uint8_t m_unHumanPlayerSlot;                         // +0x10 schema; str "m_unHumanPlayerSlot != INVALID_PLAYER_SLOT"
    CDACPlayerState* m_pHumanPlayer;                     // +0x18 schema
    uint8_t m_unEnemyPlayerSlot;                         // +0x20 schema
    CDACPlayerState* m_pEnemyPlayer;                     // +0x28 schema
    const DACTutorialDef_State* m_pCurrentTutorialState; // +0x30 str "m_pCurrentTutorialState" (StartNewGame 0x21f7ab stores FindTutorialStateByName("state_loading"))
    KeyValues3* m_pShopOverride;                         // +0x38 guess: name; KV3 array the slot-41 override 0x21ff10 reads to fill the player's shop
    KeyValues3* m_pItemChoiceOverride;                   // +0x40 guess: name; KV3 array of {"itemName"} entries the slot-42 override 0x220190 turns into item choices
};
static_assert(offsetof(CDAC_GM_Tutorial, m_pHumanPlayer) == 0x18, "Tutorial::m_pHumanPlayer");
static_assert(offsetof(CDAC_GM_Tutorial, m_pCurrentTutorialState) == 0x30, "Tutorial::m_pCurrentTutorialState");
static_assert(offsetof(CDAC_GM_Tutorial, m_pItemChoiceOverride) == 0x40, "Tutorial::m_pItemChoiceOverride");
static_assert(sizeof(CDAC_GM_Tutorial) == 0x48, "CDAC_GM_Tutorial size");

// ---- CDAC_GM_Streetfight (schema server.dll.json: sizeof 0xb0, 5 fields) ----
class CDAC_GM_Streetfight : public CDAC_GM_Turbo {
public:
    void UpdateBotBoardForNextRound(CDACPlayerState* pPlayer, int nRound) override; // src: guess - server.dll:0x2194f0
    void ApplyPrestigeDamage(CDAC_NPC* pUnit) override; // server.dll:0x219b20
    bool StartNewGame(const CDACPlayerStateList& vecPlayerStates);                // server.dll:0x2193a0 (185 B)
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0x219fc0 (713 B). guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext);       // server.dll:0x21a2a0 (483 B). guess: name
    bool InitializeConstants(const CDACGameModeSettingsMsg& msgGameModeSettings); // server.dll:0x219290 (267 B)

    uint8_t m_unUnderlord;                   // +0x98
    uint8_t m_unPlayerSlot;                  // +0x99
    uint8_t m_unBotSlot;                     // +0x9a
    uint32_t m_unStreetfightID;              // +0x9c
    uint32_t m_unPrestigeLevel;              // +0xa0
    CDACStreetfightDef* m_pStreetfight;      // +0xa8
};
static_assert(offsetof(CDAC_GM_Streetfight, m_unStreetfightID) == 0x9c, "Streetfight::m_unStreetfightID");
static_assert(offsetof(CDAC_GM_Streetfight, m_unPrestigeLevel) == 0xa0, "Streetfight::m_unPrestigeLevel");
static_assert(offsetof(CDAC_GM_Streetfight, m_pStreetfight) == 0xa8, "Streetfight::m_pStreetfight");
static_assert(sizeof(CDAC_GM_Streetfight) == 0xb0, "CDAC_GM_Streetfight size");
