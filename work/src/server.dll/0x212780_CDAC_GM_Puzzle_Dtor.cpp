// src: RTTI (.?AVCDAC_GM_Puzzle@@, vtable slot 3 scalar deleting dtor server.dll:0x212740 -> 0x212780),
//      schema (work/schemas/server.dll.json: CDACGameMode 0x10, CDAC_GM_Puzzle 0x80),
//      disasm (server.dll:0x212780..0x2128be, 318 B, 3 CHAININFO chunks; element dtor 0x1fd120).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "dac_gamemessages.pb.h"

struct CDACPlayerState;
struct DACPuzzleDef;

// src: guess - 0x80-byte combat record element destroyed out-of-line by server.dll:0x1fd120
// (four CUtlVector members at +0x18, +0x30, +0x50, +0x68).
struct DACPuzzleCombatRecord_t {
    ~DACPuzzleCombatRecord_t(); // src: server.dll:0x1fd120

    int32_t m_nRoundNumber;
    int32_t m_nCombatResult;
    float m_flDuration;
    int32_t m_nVictoryLevel;
    uint64_t m_nCombatTimestamp;
    CUtlVector<CMsgItemChangedOwner> m_vecHomeUnits;
    CUtlVector<CMsgItemChangedOwner> m_vecAwayUnits;
    uint64_t m_nCombatScore;
    CUtlVector<int32_t> m_vecHomeDamage;
    CUtlVector<int32_t> m_vecAwayDamage;
};
static_assert(sizeof(DACPuzzleCombatRecord_t) == 0x80, "DACPuzzleCombatRecord_t size");

class CDACGameMode {
public:
    virtual void* Schema_DynamicBinding();
    virtual void SaveToKV3(void* pCtx);
    virtual void LoadFromKV3(void* pCtx);
    virtual ~CDACGameMode() {}

    int32_t m_nGameModeStateUpdateNumber; // +0x08 schema
    bool m_bGameModeForceRewards;         // +0x0c schema
};
static_assert(sizeof(CDACGameMode) == 0x10, "CDACGameMode size");

class CDAC_GM_Puzzle : public CDACGameMode {
public:
    void* Schema_DynamicBinding() override;

    bool m_bUnclaimedChallenge;                                      // +0x10 schema
    int32_t m_nChallengeFlags;                                       // +0x14 guess
    uint64_t m_nChallengeToken;                                      // +0x18 guess
    const DACPuzzleDef* m_pPuzzleDef;                                // +0x20 schema
    uint8_t m_unHumanPlayerSlot;                                     // +0x28 schema
    const CDACPlayerState* m_pHumanPlayer;                           // +0x30 schema
    uint8_t m_unEnemyPlayerSlot;                                     // +0x38 schema
    const CDACPlayerState* m_pEnemyPlayer;                           // +0x40 schema
    CUtlVector<CMsgGameModeState_Puzzle_ActiveRule> m_vecActiveRules; // +0x48
    bool m_bAllRulesSatisfied;                                       // +0x60
    CUtlVector<DACPuzzleCombatRecord_t> m_vecCombatRecords;          // +0x68
};
static_assert(offsetof(CDAC_GM_Puzzle, m_vecActiveRules) == 0x48, "m_vecActiveRules offset");
static_assert(offsetof(CDAC_GM_Puzzle, m_vecCombatRecords) == 0x68, "m_vecCombatRecords offset");
static_assert(sizeof(CDAC_GM_Puzzle) == 0x80, "CDAC_GM_Puzzle size");

// server.dll:0x212780 (318 B, 3 chunks): compiler-generated ~CDAC_GM_Puzzle().
void DestroyPuzzleGameMode(CDAC_GM_Puzzle* pMode) // src: guess - forces implicit ~CDAC_GM_Puzzle emission
{
    pMode->CDAC_GM_Puzzle::~CDAC_GM_Puzzle();
}
