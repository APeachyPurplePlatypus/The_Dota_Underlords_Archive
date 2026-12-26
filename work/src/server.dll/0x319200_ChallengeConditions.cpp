// Conditions of the event challenges.
// min_unit_rank, underlord_id, health, bot_personality and tier are leaf functions without an unwind entry: compared by
// hand, no row possible. The other leaf conditions and "cost" / "concept" are not here because they do not match yet.
// src: registered by server.dll:0x3183e0 under the key given at each function
#include "include/dac_challenge_conditions.h"

#define CHALLENGE_CONDITION(name) \
    bool ChallengeCondition_##name(ChallengeConditionMap_t*, const ChallengeCondition_t* pCondition, const ChallengeEvent_t* pEvent)

// server.dll:0x319940, key "has_unit": any unit on the board whose definition id compares true
CHALLENGE_CONDITION(HasUnit)
{
    if (!pEvent->m_pPlayer)
        return false;
    for (CDACUnitState* pUnitState : pEvent->m_pPlayer->m_vecUnits) {
        if (pUnitState->m_Position.y == -1)
            continue;
        if (CompareWithCondition(pCondition, pUnitState->m_pUnitDef->m_nID))
            return true;
    }
    return false;
}

// server.dll:0x319a00, key "min_unit_rank"
CHALLENGE_CONDITION(MinUnitRank)
{
    if (!pEvent->m_pPlayer)
        return false;
    int nMinRank = 0;
    for (CDACUnitState* pUnitState : pEvent->m_pPlayer->m_vecUnits) {
        if (pUnitState->m_Position.y == -1)
            continue;
        if (pUnitState->m_nRank < nMinRank || nMinRank == 0)
            nMinRank = pUnitState->m_nRank;
    }
    return CompareWithCondition(pCondition, nMinRank);
}

inline const DACUnitDef* GetUnitDef(const CDAC_NPC* pUnit)
{
    return g_pDACGameRules ? g_pDACGameManager->FindUnitDefinition(pUnit->m_nUnitID) : nullptr;
}

// server.dll:0x31a640, key "killer_cost"
CHALLENGE_CONDITION(KillerCost)
{
    int nCost = pEvent->m_pSourceUnitState ? pEvent->m_pSourceUnitState->m_pUnitDef->m_nGoldCost : 0;
    if (nCost == 0 && pEvent->m_pSourceUnit)
        nCost = GetUnitDef(pEvent->m_pSourceUnit)->m_nGoldCost;
    return CompareWithCondition(pCondition, nCost);
}

// server.dll:0x31aca0, key "underlord_id"
CHALLENGE_CONDITION(UnderlordID)
{
    return CompareWithCondition(pCondition, pEvent->m_pPlayer->m_underlordLoadout.m_Underlord.m_Value);
}

// server.dll:0x31ad10, key "health"
CHALLENGE_CONDITION(Health)
{
    return CompareWithCondition(pCondition, pEvent->m_pPlayer->m_pHealth->m_nHealth);
}

// server.dll:0x31ad80, key "game_mode"
CHALLENGE_CONDITION(GameMode)
{
    CDACGameMode* pGameMode = g_pDACGameRules->m_pGameMode;
    int nGameMode = pGameMode ? pGameMode->GetGameMode() : 0;
    return CompareWithCondition(pCondition, nGameMode);
}

// The event of a bot carries its personality above this offset. guess: name and meaning
const int k_nBotPersonalityOffset = 20;

// server.dll:0x31ae40, key "bot_personality"
CHALLENGE_CONDITION(BotPersonality)
{
    return CompareChallengeValue(pCondition->m_eOperator, pEvent->m_nValue, pCondition->m_nValue + k_nBotPersonalityOffset);
}

// server.dll:0x31af30, key "tier"
CHALLENGE_CONDITION(Tier)
{
    int nTier = pEvent->m_nValue;
    if (pEvent->m_pUnitState)
        nTier = pEvent->m_pUnitState->m_pUnitDef->m_nDraftTier;
    return CompareWithCondition(pCondition, nTier);
}

// ---- Conditions that can only be equal or different ----

// server.dll:0x319ef0, key "round_type": "pve" is a round against a neutral wave
CHALLENGE_CONDITION(RoundType)
{
    if (pCondition->m_eOperator != k_EChallengeOperator_Equal && pCondition->m_eOperator != k_EChallengeOperator_NotEqual)
        return false;
    if (!pEvent->m_pPlayer)
        return false;
    bool bExpectPvE = strcmp(pCondition->m_strValue.Get(), "pve") == 0;
    bool bIsPvP = pEvent->m_pPlayer->m_pOpponentNeutralWave == nullptr;
    return CompareChallengeIdentity(bIsPvP != bExpectPvE, true, pCondition->m_eOperator);
}

// server.dll:0x319ce0, key "item_type": only the value "global" (item type 0) is known
CHALLENGE_CONDITION(ItemType)
{
    if (pCondition->m_eOperator != k_EChallengeOperator_Equal && pCondition->m_eOperator != k_EChallengeOperator_NotEqual)
        return false;
    if (!pEvent->m_pItemDef)
        return false;
    if (!pCondition->m_strValue.IsEqual_CaseSensitive("global"))
        return false;
    return CompareChallengeValue(pCondition->m_eOperator, 0, pEvent->m_pItemDef->m_eType);
}

// server.dll:0x319dd0, key "round_result". The numbers are values of ERoundCombatResult: 0 draw, 1 victory, 2 defeat
CHALLENGE_CONDITION(RoundResult)
{
    if (pCondition->m_eOperator != k_EChallengeOperator_Equal && pCondition->m_eOperator != k_EChallengeOperator_NotEqual)
        return false;
    if (!pEvent->m_pPlayer)
        return false;
    int nExpected;
    if (pCondition->m_strValue.IsEqual_CaseSensitive("victory"))
        nExpected = 1;
    else
        nExpected = pCondition->m_strValue.IsEqual_CaseSensitive("draw") ? 0 : 2;
    return CompareChallengeValue<int>(pCondition->m_eOperator, nExpected, pEvent->m_pPlayer->m_eCombatResult);
}

// The event names the team that fights for the local side; the two teams are 2 and 3.
// server.dll:0x318e70, key "player"
CHALLENGE_CONDITION(Player)
{
    if (pCondition->m_eOperator != k_EChallengeOperator_Equal && pCondition->m_eOperator != k_EChallengeOperator_NotEqual)
        return false;
    if (!pEvent->m_pUnit)
        return false;
    uint32_t unTeam;
    if (pCondition->m_strValue.IsEqual_CaseSensitive("local"))
        unTeam = pEvent->m_bMirrorTeams ? 3 : 2;
    else if (pCondition->m_strValue.IsEqual_CaseSensitive("opponent"))
        unTeam = pEvent->m_bMirrorTeams ? 2 : 3;
    else
        return false;
    return CompareChallengeValue<uint32_t>(pCondition->m_eOperator, unTeam, pEvent->m_pUnit->m_iTeamNum);
}

// server.dll:0x318fc0, key "source_player"
CHALLENGE_CONDITION(SourcePlayer)
{
    if (pCondition->m_eOperator != k_EChallengeOperator_Equal && pCondition->m_eOperator != k_EChallengeOperator_NotEqual)
        return false;
    if (!pEvent->m_pSourceUnit)
        return false;
    uint32_t unTeam;
    if (pCondition->m_strValue.IsEqual_CaseSensitive("local"))
        unTeam = pEvent->m_bMirrorTeams ? 3 : 2;
    else if (pCondition->m_strValue.IsEqual_CaseSensitive("opponent"))
        unTeam = pEvent->m_bMirrorTeams ? 2 : 3;
    else
        return false;
    return CompareChallengeValue<uint32_t>(pCondition->m_eOperator, unTeam, pEvent->m_pSourceUnit->m_iTeamNum);
}
