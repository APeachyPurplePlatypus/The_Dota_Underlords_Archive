// src: RTTI .?AVCDAC_GM_Duos@@ (vtable 0xccb9f8), .?AVCDAC_GM_Normal@@ (vtable 0xd3b858);
//      schema server.dll.json CDACGameMode (0x10), CDAC_GM_Normal (0x98), CDAC_GM_Duos (0x328);
//      server.dll:0x1d77c0 (917 B).
#include <stddef.h>
#include <stdint.h>
#include <utility>

#include "source2/dac_player_slot.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlpair.h"
#include "source2/tier1/utlrbtree.h"
#include "source2/tier1/utlvector.h"

class CDACPlayerState;
enum EDACLobbyTeam : int;

struct PlayerSlotPair_t {
    PlayerSlot_t m_unPlayerSlot1; // +0x00 guess: member name
    PlayerSlot_t m_unPlayerSlot2; // +0x01 guess: member name
};
static_assert(sizeof(PlayerSlotPair_t) == 2, "PlayerSlotPair_t size");

template <typename K>
struct CDefLess {
    bool operator()(const K& lhs, const K& rhs) const { return lhs < rhs; }
};

template <typename K, typename T, typename I = int, typename LessFunc_t = CDefLess<K> >
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };

    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const {
            return m_LessFunc(left.key, right.key);
        }
        LessFunc_t m_LessFunc;
    };

    typedef CUtlRBTree<Node_t, I, CKeyLess, CUtlMemory<UtlRBTreeNode_t<Node_t, I>, I> > CTree;

    CUtlMap(int growSize = 0, int initSize = 0, const LessFunc_t& lessfunc = LessFunc_t())
        : m_Tree(growSize, initSize, CKeyLess(lessfunc)) {}

    CTree m_Tree;
};
static_assert(sizeof(CUtlMap<int32_t, int32_t, int32_t>) == 0x30, "CUtlMap size");

class CDACGameMode {
public:
    CDACGameMode() {}
    virtual ~CDACGameMode();

    int32_t m_nGameModeStateUpdateNumber = 0; // +0x08 schema
    bool m_bGameModeForceRewards = false;     // +0x0c schema
};
static_assert(sizeof(CDACGameMode) == 0x10, "CDACGameMode size");

class CDAC_GM_Normal : public CDACGameMode {
public:
    CDAC_GM_Normal() {}

    PlayerSlot_t m_nLastOddPlayerSlot;                                                        // +0x10 schema
    CUtlVector<PlayerSlot_t> m_vecOddPlayerSlots;                                             // +0x18..+0x30
    CUtlHashMapLarge<PlayerSlot_t, PlayerSlot_t> m_mapPlayerSlotToPreviousPlayerOpponentSlot; // +0x30..+0x88 schema
    int32_t m_nNextFinalPlace = 0;                                                            // +0x88 schema
    uint32_t m_rtGameStartTime = 0;                                                           // +0x8c schema
    bool m_bRoundIsNeutralFight = false;                                                      // +0x90 schema
    int32_t m_nNeutralRoundState = 0;                                                         // +0x94 guess: name
};
static_assert(sizeof(CDAC_GM_Normal) == 0x98, "CDAC_GM_Normal size");

class CDAC_GM_Duos : public CDAC_GM_Normal {
public:
    CDAC_GM_Duos();

    using PlayerStatePair_t = std::pair<const CDACPlayerState*, const CDACPlayerState*>;
    using CombatPairing_t = CUtlPair<EDACLobbyTeam, EDACLobbyTeam>;

    CUtlHashMapLarge<EDACLobbyTeam, PlayerStatePair_t> m_mapLobbyTeamToPlayerStatePair;            // +0x98..+0xf0 schema
    CUtlHashMapLarge<EDACLobbyTeam, PlayerSlotPair_t> m_mapLobbyTeamToPlayerSlotPair;              // +0xf0..+0x148 schema
    CUtlHashMapLarge<PlayerSlot_t, EDACLobbyTeam> m_mapPlayerSlotToLobbyTeam;                      // +0x148..+0x1a0 schema
    CUtlHashMapLarge<const CDACPlayerState*, const CDACPlayerState*> m_mapPlayerStateToPartnerPlayerState; // +0x1a0..+0x1f8
    int32_t m_nNextTeamFinalPlace = 0;                                                             // +0x1f8 guess: name
    CUtlVector<EDACLobbyTeam> m_vecActiveLobbyTeams;                                               // +0x200..+0x218 guess: name
    CUtlVector<CombatPairing_t> m_vecLastCombatPairings;                                           // +0x218..+0x230 schema
    CUtlVector<CombatPairing_t> m_vecSecondLastCombatPairings;                                     // +0x230..+0x248 schema
    CUtlHashMapLarge<EDACLobbyTeam, int32_t> m_mapLobbyTeamCombatHistory;                          // +0x248..+0x2a0 guess: name
    CUtlHashMapLarge<CombatPairing_t, EDACLobbyTeam> m_mapCombatPairingToLastHomeTeam;             // +0x2a0..+0x2f8 schema
    CUtlMap<int32_t, int32_t, int32_t> m_mapCombatTeamOrder;                                       // +0x2f8..+0x328 guess: name
};
static_assert(sizeof(CDAC_GM_Duos) == 0x328, "CDAC_GM_Duos size");

CDAC_GM_Duos::CDAC_GM_Duos()
{
}
