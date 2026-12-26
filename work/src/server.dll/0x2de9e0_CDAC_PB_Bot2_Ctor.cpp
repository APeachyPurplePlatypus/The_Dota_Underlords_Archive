// src: RTTI (.?AVCDAC_PB_Bot2@@ in server.dll, vtable 0xdf78e8);
//      schema (work/schemas/server.dll.json: CDAC_PB_Bot2 sizeof 0x2a8, base IDACPlayerBot 0x10).
// Reconstructed constructor CDAC_PB_Bot2::CDAC_PB_Bot2 (server.dll:0x2de9e0, 587 B).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/tier1_containers.h"
#include "source2/dac_player_slot.h"
#include "source2/dac_shareddefs.h"
#include "source2/dac_unit_state.h"
#include "source2/tier1/utlpair.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/generichash.h"

enum EUnitKeyword : int;

class CUtlHashMapBitVecCtor {
public:
    void ClearAll() {
        if (m_pInt) {
            memset(m_pInt, 0, static_cast<size_t>(m_numInts) * sizeof(uint32_t));
        }
    }
    CUtlHashMapBitVecCtor() {
        memset(this, 0, sizeof(*this));
        ClearAll();
    }
    int32_t m_numBits;
    int32_t m_numInts;
    uint32_t m_iBitStringStorage;
    uint32_t* m_pInt;
};
static_assert(sizeof(CUtlHashMapBitVecCtor) == 0x18, "CUtlHashMapBitVecCtor size");

template <typename K> struct HashFunctorMurmur2Bot {
    uint32_t operator()(const K& key) const { return MurmurHash2(&key, sizeof(key), 0x3501a674u); }
};

template <typename K, typename T, typename L = CDefEquals<K>, typename H = HashFunctorMurmur2Bot<K> >
class CUtlHashMapBot {
public:
    typedef int IndexType_t;
    enum { kInvalidIndex = -1 };
    struct HashBucket_t { IndexType_t m_iNode; };
    struct Node_t { K m_key; T m_elem; IndexType_t m_iNextNode; };

    CUtlHashMapBot() {
        m_cElements = 0;
        m_nMaxElement = 0;
        m_nMinRehashedBucket = kInvalidIndex;
        m_nMaxRehashedBucket = kInvalidIndex;
        m_iNodeFreeListHead = kInvalidIndex;
    }

    CUtlVector<HashBucket_t> m_vecHashBuckets;
    CUtlHashMapBitVecCtor m_bitsMigratedBuckets;
    CUtlMemory<Node_t> m_memNodes;
    IndexType_t m_iNodeFreeListHead;
    IndexType_t m_cElements;
    IndexType_t m_nMaxElement;
    IndexType_t m_nMinRehashedBucket;
    IndexType_t m_nMaxRehashedBucket;
    L m_EqualityFunc;
    H m_HashFunc;
};
static_assert(sizeof(CUtlHashMapBot<int32_t, int32_t>) == 0x58, "CUtlHashMapBot size");

class IDACPlayerBot {
public:
    IDACPlayerBot() : m_nDifficulty(0) {}
    virtual ~IDACPlayerBot();
    int32_t m_nDifficulty;
};
static_assert(sizeof(IDACPlayerBot) == 0x10, "IDACPlayerBot size");

class CDAC_PB_Bot2 : public IDACPlayerBot {
public:
    CDAC_PB_Bot2();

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
    CUtlVector<DACBoardPosition_t> m_vecBoardPriority_Melee;    // +0x38
    CUtlVector<DACBoardPosition_t> m_vecBoardPriority_Ranged;   // +0x50
    CUtlVector<DACBoardPosition_t> m_vecBoardPriority_Assassin; // +0x68
    CUtlHashMapBot<int32_t, int32_t> m_mapUnitCounts;     // +0x80
    CUtlVector<CDACUnitState*> m_vecKnights;              // +0xd8
    bool m_bUnitKeywords[56];                             // +0xf0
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
    CUtlVector<CUtlPair<uint32_t, float> > m_vecItemOffsets; // +0x220
    int32_t m_nUnitsBoughtThisRound;                      // +0x238
    int32_t m_nUnitsCombinedThisRound;                    // +0x23c
    int32_t m_nRoundsSinceBoughtUnit;                     // +0x240
    bool m_bSentGG;                                       // +0x244
    int32_t m_nLastHealth;                                // +0x248
    bool m_bSentDuosRequest;                              // +0x24c
    CUtlVector<int32_t> m_vecTeammateRequestedUnits;      // +0x250
    CUtlVector<int32_t> m_vecOurRequestedUnits;           // +0x268
    CUtlVector<EUnitKeyword> m_vecTeammateRequestedKeywords; // +0x280
    double m_flLastThanks;                                // +0x298
    int32_t m_nCheatCounter;                              // +0x2a0
};
static_assert(sizeof(CDAC_PB_Bot2) == 0x2a8, "CDAC_PB_Bot2 size");

CDAC_PB_Bot2::CDAC_PB_Bot2()
    : m_bAllowBuySell(true),
      m_bAllowUnderlord(true),
      m_nRoundNumber(0),
      m_nLastPersonalityConsideredRound(0),
      m_flBoardNoiseMagnitude(0.0f),
      m_flBoardHorizontalPreference(0.0f),
      m_flBoardVerticalPreference(0.0f),
      m_nLowestPowerLevel(99),
      m_nPowerLevelTotal(0),
      m_nBoardUnits(0),
      m_nBenchUnits(0),
      m_nFallbacksDesired(0),
      m_nMaxUnitCapToBuyFor(1),
      m_bSetBoardOccupied{},
      m_pLowestPLUnit(nullptr),
      m_bNeedsReposition(false),
      m_bNeedsItemAssign(false),
      m_bNeedsUnitRemap(true),
      m_bAllowCombines(true),
      m_bAllowLevel3(true),
      m_bFollowBoughtSynergies(true),
      m_bSellOld(true),
      m_bKeepCombineds(true),
      m_nMaxLevelToBuy(-1),
      m_nMaxTier(99),
      m_bAllowRerolls(true),
      m_bCareAboutDupes(true),
      m_bPersonality(false),
      m_nMaxTierForLevel3(3),
      m_nMaxGoingToLevel3(3),
      m_nPersonality(-1),
      m_nUnitsBoughtThisRound(0),
      m_nUnitsCombinedThisRound(0),
      m_nRoundsSinceBoughtUnit(0),
      m_bSentGG(false),
      m_nLastHealth(100),
      m_bSentDuosRequest(false),
      m_flLastThanks(0.0) {
}
