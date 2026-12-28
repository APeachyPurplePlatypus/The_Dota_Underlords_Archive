// src: disasm (server.dll:0x1c54b0..0x1c55e8, 312 B, 7 CHAININFO chunks);
//      callees: DACGameConstants (0x1a34e0), CDACPlayerLevel::AddExperience (0x327180),
//      CChallengeManager::RecordEvent (0x318040, LTCG dead 5th parameter);
//      guess - CDACGameRules::BuyExperience.

#include <stdint.h>

#include "source2/server_dac_gamerules_w20.h"
#include "source2/tier1/utlmap.h"
#include "../server.dll/include/dac_challenge_conditions.h"

class IDACGameModeBuyExpView {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56();
    virtual bool CanBuyExperience(); // slot 57 (+0x1c8)
};

struct CChallengeTrackerDef {
    uint32_t m_unChallengeID;
    int32_t m_nEventID;
    CUtlString m_strName;
    CUtlString m_strDescription;
    CUtlVector<void*> m_vecConditions;
    int32_t m_nGoalValue;
    int32_t m_nFlags;
    CUtlMap<uint16_t, CUtlVector<void*>, int, CDefLess<uint16_t>> m_mapEventTriggers;
};
static_assert(offsetof(CChallengeTrackerDef, m_mapEventTriggers) == 0x38, "CChallengeTrackerDef::m_mapEventTriggers");

struct CPlayerChallengeTracker {
    CChallengeTrackerDef* m_pDef;
    PlayerSlot_t m_unPlayerSlot;
    int32_t m_nProgress;
    uint32_t m_unSequenceID;
    int32_t m_nMaxProgress;
    uint64_t m_nUpdateToken;
    CUtlMap<int32_t, int32_t, int, CDefLess<int32_t>> m_mapConditionCounts;
    ChallengeEvent_t m_Event;
    void EvaluateEvent(uint16_t eEventType); // src: server.dll:0x3181e0 (guess)
};
static_assert(offsetof(CPlayerChallengeTracker, m_mapConditionCounts) == 0x20, "CPlayerChallengeTracker::m_mapConditionCounts");
static_assert(offsetof(CPlayerChallengeTracker, m_Event) == 0x50, "CPlayerChallengeTracker::m_Event");

class CChallengeManager {
public:
    void RecordEvent(
        uint16_t eEventType,
        PlayerSlot_t unPlayerSlot,
        const DACItemDef* pItemDef,
        void* pUnusedSource,
        CDACUnitState* pUnitState,
        CDACPlayerState* pPlayer,
        CDAC_NPC* pUnit,
        CDAC_NPC* pSourceUnit,
        int32_t nValue,
        const char* pszConcept);

    CUtlHashMapLarge<PlayerSlot_t, CUtlVector<CPlayerChallengeTracker*>> m_mapPlayerTrackers;
};

template<>
int CUtlHashMapLarge<PlayerSlot_t, CUtlVector<CPlayerChallengeTracker*>>::Find(const PlayerSlot_t& key) const;

void CChallengeManager::RecordEvent(
    uint16_t eEventType,
    PlayerSlot_t unPlayerSlot,
    const DACItemDef* pItemDef,
    void* /*pUnusedSource*/,
    CDACUnitState* pUnitState,
    CDACPlayerState* pPlayer,
    CDAC_NPC* pUnit,
    CDAC_NPC* pSourceUnit,
    int32_t nValue,
    const char* pszConcept)
{
    int nIdx = m_mapPlayerTrackers.Find(unPlayerSlot);
    if (nIdx == m_mapPlayerTrackers.InvalidIndex())
        return;

    const CUtlVector<CPlayerChallengeTracker*>& vecTrackers = m_mapPlayerTrackers.Element(nIdx);
    for (CPlayerChallengeTracker* pTracker : vecTrackers) {
        if (pTracker->m_pDef->m_mapEventTriggers.Find(eEventType) !=
            pTracker->m_pDef->m_mapEventTriggers.InvalidIndex()) {
            pTracker->m_Event.m_pPlayer = pPlayer;
            pTracker->m_Event.m_pSourcePlayer = nullptr;
            pTracker->m_Event.m_pUnitState = pUnitState;
            pTracker->m_Event.m_pSourceUnitState = nullptr;
            pTracker->m_Event.m_pUnitDef = nullptr;
            pTracker->m_Event.m_pUnit = pUnit;
            pTracker->m_Event.m_pSourceUnit = pSourceUnit;
            pTracker->m_Event.m_pItemDef = pItemDef;
            pTracker->m_Event.m_nValue = nValue;
            pTracker->m_Event.m_bMirrorTeams = (pPlayer && pPlayer->m_eCombatType == 3);
            pTracker->m_Event.m_strConcept.Set(pszConcept);
            pTracker->EvaluateEvent(eEventType);
        }
    }
}

extern CChallengeManager g_ChallengeManager; // src: server.dll:0x12757d0 (guess)

// Keeps all live parameters of RecordEvent live under /GL while letting LTCG drop the unused 5th argument.
void RecordChallengeEventKeepLive(
    CChallengeManager* pMgr,
    uint16_t eEventType,
    PlayerSlot_t unPlayerSlot,
    const DACItemDef* pItemDef,
    void* pUnusedSource,
    CDACUnitState* pUnitState,
    CDACPlayerState* pPlayer,
    CDAC_NPC* pUnit,
    CDAC_NPC* pSourceUnit,
    int32_t nValue,
    const char* pszConcept)
{
    pMgr->RecordEvent(
        eEventType,
        unPlayerSlot,
        pItemDef,
        pUnusedSource,
        pUnitState,
        pPlayer,
        pUnit,
        pSourceUnit,
        nValue,
        pszConcept);
}

static inline int ClampGold(int nValue, int nMin, int nMax)
{
    if (nValue < nMin)
        return nMin;
    if (nValue > nMax)
        return nMax;
    return nValue;
}

class CDACGameRulesBuyExp : public CDACGameRules {
public:
    void BuyExperience(PlayerSlot_t unPlayerSlot);
};

void CDACGameRulesBuyExp::BuyExperience(PlayerSlot_t unPlayerSlot)
{
    CDACPlayerState* pPlayer = GetPlayerStateForModify(unPlayerSlot);
    if (!pPlayer)
        return;

    if (!reinterpret_cast<IDACGameModeBuyExpView*>(g_pDACGameRules->m_pGameMode)->CanBuyExperience())
        return;

    int nCost = DACGameConstants()->m_nExperiencePurchaseGoldCost;
    int nExpAmount = DACGameConstants()->m_nExperiencePurchaseAmount;
    if (pPlayer->m_nGold < nCost)
        return;

    if (!pPlayer->m_pLevel->AddExperience(nExpAmount))
        return;

    g_ChallengeManager.RecordEvent(
        0x22,
        unPlayerSlot,
        nullptr,
        nullptr,
        nullptr,
        pPlayer,
        nullptr,
        nullptr,
        nCost,
        nullptr);

    int nDelta = -nCost;
    pPlayer->m_nRoundGoldCounter += ClampGold(nDelta, 0, 99 - pPlayer->m_nGold);
    pPlayer->m_nGold = ClampGold(pPlayer->m_nGold + nDelta, 0, 99);
    pPlayer->m_unGoldSpentInLevelsThisRound += nCost;
}
