// src: DAC_BotPersonality_t (RTTI, loader keys host.dll:0x1ba470), CDACGameRules::m_vecUnitPool (constructor 0x1a4540),
//      caller: the choice of a bot personality server.dll:0x2e0090
#include "source2/server_dac_gamerules_w20.h"

#include "include/dac_bot_personality.h"
#include "source2/dac_game_manager.h"

// guess: names of the functions
static int CountOf(const CUtlVector<int32_t>& vecIDs, int nID) {
    int nCount = 0;
    for (int i = 0; i < vecIDs.Count(); ++i) {
        if (vecIDs[i] == nID)
            ++nCount;
    }
    return nCount;
}

static int CountUnitsInPool(const CDACGameRules* pRules, int nUnitID) {
    const DACUnitDef* pUnitDef = g_pDACGameManager->FindUnitDefinition(nUnitID);
    int nUnits = 0;
    if (pUnitDef && pUnitDef->m_nDraftTier > 0) {
        const size_t nPool = pUnitDef->m_nDraftTier - 1;
        if (nPool < sizeof(pRules->m_vecUnitPool) / sizeof(pRules->m_vecUnitPool[0]))
            nUnits = CountOf(pRules->m_vecUnitPool[nPool], nUnitID);
    }
    return nUnits;
}

// server.dll:0x2dfd00 (912 B). Ten times the average number of copies the shared pool still holds of the
// personality's units of one draft tier.
int GetAveragePoolCopiesTimesTen(const DAC_BotPersonality_t* pPersonality, int nDraftTier) {
    int nCopies = 0;
    CUtlVector<const DACUnitDef*> vecCounted;

    int nMaxLevel = pPersonality->m_nMaxLevelToBuy;
    if (nMaxLevel <= 0)
        nMaxLevel = DACGameConstants()->m_vecPlayerExperienceTable.Count();
    const int nUnitCount = nMaxLevel < pPersonality->m_vecUnits.Count() ? nMaxLevel : pPersonality->m_vecUnits.Count();

    for (int i = 0; i < nUnitCount; ++i) {
        const DACUnitDef* pUnitDef = pPersonality->m_vecUnits[i];
        if (!pUnitDef || pUnitDef->m_nDraftTier != nDraftTier || vecCounted.HasElement(pUnitDef))
            continue;
        nCopies += CountUnitsInPool(g_pDACGameRules, pUnitDef->m_nID);
        vecCounted.AddToTail(pUnitDef);
    }

    if (vecCounted.Count() <= 0)
        return 0;
    return nCopies * 10 / vecCounted.Count();
}
