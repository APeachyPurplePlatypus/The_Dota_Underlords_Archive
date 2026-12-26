// server.dll:0x3254e0 (315 B): the shop odds of the five unit tiers at a player level
// src: schema CDACGameConstants::m_vecUnitTierOddsTable, TierChancePerHeroRank; the callers (server.dll:0x1bcd50, 0x21d120,
//      0x2e4720) pass the level of a player minus one and walk the five floats of the result. guess: function name
#include "source2/tier0_memalloc.h"
#include "source2/server_gamemodes.h"
#include "source2/game_vector_element_types.h"

extern const TierChancePerHeroRank g_NoUnitTierOdds; // src: server.dll:0x12a58f0 guess: name

TierChancePerHeroRank GetUnitTierOdds(int nLevelIndex) {
    CUtlVector<TierChancePerHeroRank> vecOddsTable = DACGameConstants()->m_vecUnitTierOddsTable;

    int nLastIndex = vecOddsTable.Count() - 1;
    int nIndex = nLevelIndex > nLastIndex ? nLastIndex : (nLevelIndex < 0 ? 0 : nLevelIndex);
    if (vecOddsTable.IsValidIndex(nIndex))
        return vecOddsTable[nIndex];
    return g_NoUnitTierOdds;
}
