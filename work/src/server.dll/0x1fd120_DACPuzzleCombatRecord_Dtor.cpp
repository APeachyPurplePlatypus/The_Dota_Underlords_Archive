// src: disasm (server.dll:0x1fd120..0x1fd306, 486 B, 3 CHAININFO chunks; called by ~CDAC_GM_Puzzle
//      at server.dll:0x212780 to destroy elements of m_vecCombatRecords).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "dac_gamemessages.pb.h"

// src: guess - 0x80-byte combat record element of CDAC_GM_Puzzle::m_vecCombatRecords
struct DACPuzzleCombatRecord_t {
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

// server.dll:0x1fd120 (486 B, 3 chunks): compiler-generated ~DACPuzzleCombatRecord_t().
void DestroyPuzzleCombatRecord(DACPuzzleCombatRecord_t* pRecord) // src: guess - forces implicit ~DACPuzzleCombatRecord_t emission
{
    pRecord->DACPuzzleCombatRecord_t::~DACPuzzleCombatRecord_t();
}
