// src: RTTI (.?AVCDACGameMode@@, .?AVCDAC_GM_Normal@@, .?AVCDAC_GM_Turbo@@,
//      .?AVCDAC_GM_Duos@@, .?AVCDAC_GM_Puzzle@@, .?AVCDAC_GM_Sandbox@@, .?AVCDAC_GM_Streetfight@@);
//      strings ("m_nGameModeStateUpdateNumber", "CDAC_GM_Duos::FilterTakeCombatDamage",
//      "CDAC_GM_Puzzle::GetMaxCombatRoundDuration", "CDAC_GM_Puzzle::InitializeConstants",
//      "CDAC_GM_Streetfight::StartNewGame", "CDAC_GM_Streetfight::InitializeConstants") in server.dll

#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_gamemodes.h"

// server.dll:0x1a3fb0 (178 B)
void CDACGameMode::LoadFromKV3(CKV3TransferLoadContext* pCtx) {
    int32_t nDefault = 0;
    DAC_KV3LoadInt32(
        pCtx,
        CDAC_KV3MemberName{ 0x811ca399u, "m_nGameModeStateUpdateNumber" },
        &m_nGameModeStateUpdateNumber,
        &nDefault);

    CDAC_KV3Value* pMember = pCtx->m_pRoot->FindMember(
        CDAC_KV3MemberName{ 0x5b5cf83au, "m_bGameModeForceRewards" },
        &nDefault);
    if (pMember) {
        m_bGameModeForceRewards = pMember->GetBool();
    } else {
        CDAC_KV3Value defaultVal(true);
        m_bGameModeForceRewards = defaultVal.GetBool();
    }
}

// server.dll:0x1d8eb0 (45 B)
int32_t CDAC_GM_Duos::AssignFinalPlace(CDACPlayerState* pPlayer) {
    CDACPlayerState* pPartner = GetPartnerPlayerState(pPlayer);
    int32_t nPartnerPlace = pPartner->m_nFinalPlace;
    if (nPartnerPlace != 0) {
        return nPartnerPlace;
    }
    return m_nNextFinalPlace--;
}

// server.dll:0x1dbbe0 (134 B)
bool CDAC_GM_Duos::FilterTakeCombatDamage(CDACPlayerState* pPlayer) {
    CDACPlayerState* pPartner = GetPartnerPlayerState(pPlayer);
    DAC_GM_ASSERT(pPartner, "CDAC_GM_Duos::FilterTakeCombatDamage");
    uint8_t unSlot = pPlayer->m_unPlayerSlot.m_Data;
    uint8_t unPartnerSlot = pPartner->m_unPlayerSlot.m_Data;
    Msg("CDAC_GM_Duos::FilterTakeCombatDamage( %u ): %s\n",
        unSlot,
        (unSlot > unPartnerSlot) ? "Ignore Damage" : "Apply Damage");
    return unSlot > unPartnerSlot;
}

// server.dll:0x1d7e50 (248 B)
CDAC_IntVector CDAC_GM_Duos::GetXPTable() {
    CDAC_IntVector vecXP = { 0, 1, 2, 7, 22, 42, 67, 102, 142, 187 };
    int32_t* pCur = vecXP.m_Memory.m_pMemory;
    int32_t* pEnd = pCur + vecXP.m_Size;
    for (; pCur != pEnd; ++pCur) {
        *pCur += *pCur;
    }
    return vecXP;
}

// server.dll:0x213e40 (144 B)
float CDAC_GM_Puzzle::GetMaxCombatRoundDuration() {
    CDACPuzzleRule* pRule = m_pRules;
    CDACPuzzleRule* pEnd = pRule + m_nRuleCount;
    for (; pRule != pEnd; ++pRule) {
        if (pRule->m_eRuleType == 6) {
            const CDACPuzzleRule& msgRule = *pRule;
            DAC_GM_ASSERT(msgRule.constraints_size() == 1, "CDAC_GM_Puzzle::GetMaxCombatRoundDuration");
            if (msgRule.constraints_size() >= 1) {
                return static_cast<float>(msgRule.m_pConstraints[0].m_nDurationSeconds);
            }
        }
    }
    return g_pConVar_MaxCombatRoundDuration->m_fValue;
}

// server.dll:0x212a10 (171 B)
bool CDAC_GM_Puzzle::InitializeConstants(const CDACGameModeSettingsMsg& msgGameModeSettings) {
    DAC_GM_ASSERT(msgGameModeSettings.has_puzzle_id(), "CDAC_GM_Puzzle::InitializeConstants");
    if (!msgGameModeSettings.has_puzzle_id()) {
        return false;
    }
    uint32_t unPuzzleID = msgGameModeSettings.m_unPuzzleID;
    if (unPuzzleID == 0) {
        return false;
    }
    m_pPuzzleDef = g_pDACGameManager->FindPuzzleDef(unPuzzleID);
    DAC_GM_ASSERT(m_pPuzzleDef, "CDAC_GM_Puzzle::InitializeConstants");
    if (!m_pPuzzleDef) {
        return false;
    }
    return true;
}

// server.dll:0x0c8d60 (273 B)
CDAC_IntVector CDAC_GM_Puzzle::GetAvailableRounds() {
    CDAC_IntVector vecRounds;
    for (int32_t nRound = 0; nRound < 100; ++nRound) {
        if (GetRoundConfig(0, nRound, nRound) != -1) {
            vecRounds.AddToTail(nRound);
        }
    }
    return vecRounds;
}

// server.dll:0x2181b0 (261 B)
void CDAC_GM_Sandbox::LoadFromKV3(CKV3TransferLoadContext* pCtx) {
    int32_t nDefault = 0;
    DAC_KV3LoadInt32(
        pCtx,
        CDAC_KV3MemberName{ 0x811ca399u, "m_nGameModeStateUpdateNumber" },
        &m_nGameModeStateUpdateNumber,
        &nDefault);

    CDAC_KV3Value* pMember = pCtx->m_pRoot->FindMember(
        CDAC_KV3MemberName{ 0x5b5cf83au, "m_bGameModeForceRewards" },
        &nDefault);
    if (pMember) {
        m_bGameModeForceRewards = pMember->GetBool();
    } else {
        CDAC_KV3Value defaultVal(true);
        m_bGameModeForceRewards = defaultVal.GetBool();
    }

    uint32_t nDefaultSlot = 0;
    DAC_KV3LoadUint8(
        pCtx,
        CDAC_KV3MemberName{ 0x84033003u, "m_unHumanPlayerSlot" },
        &m_unHumanPlayerSlot,
        &nDefaultSlot);
    DAC_KV3LoadUint8(
        pCtx,
        CDAC_KV3MemberName{ 0x2c4724a4u, "m_unEnemyPlayerSlot" },
        &m_unEnemyPlayerSlot,
        &nDefaultSlot);
}

// server.dll:0x2193a0 (185 B)
bool CDAC_GM_Streetfight::StartNewGame(const CDACPlayerStateList& vecPlayerStates) {
    m_nNextFinalPlace = vecPlayerStates.Count();
    m_rtGameStartTime = g_rtDACServerTime;
    if (g_pDACGameRulesGM->m_bIsTestMode) {
        return true;
    }
    DAC_GM_ASSERT(vecPlayerStates.Count() == 2, "CDAC_GM_Streetfight::StartNewGame");
    if (vecPlayerStates.Count() != 2) {
        return false;
    }
    CDACPlayerState* pHuman = vecPlayerStates[0];
    if (!pHuman) {
        return false;
    }
    if (m_pStreetfight->m_bIgnorePrestige) {
        m_unPrestigeLevel = 0;
    } else {
        m_unPrestigeLevel = pHuman->m_unPrestigeLevel;
    }
    return true;
}

// server.dll:0x219290 (267 B)
bool CDAC_GM_Streetfight::InitializeConstants(const CDACGameModeSettingsMsg& msgGameModeSettings) {
    DAC_GM_ASSERT(msgGameModeSettings.has_streetfight_settings(), "CDAC_GM_Streetfight::InitializeConstants");
    if (!msgGameModeSettings.has_streetfight_settings()) {
        return false;
    }
    uint32_t unID = msgGameModeSettings.m_pStreetfightSettings->m_unStreetfightID;
    if (unID == 0) {
        return false;
    }
    CDACGameRulesGMView* pRules = g_pDACGameRulesGM;
    m_unStreetfightID = unID;
    if (pRules->m_bIsTestMode) {
        m_unPrestigeLevel = msgGameModeSettings.streetfight_settings().m_unPrestigeLevel;
    }
    m_pStreetfight = g_pDACGameManager->FindStreetfightDef(unID);
    DAC_GM_ASSERT(m_pStreetfight, "CDAC_GM_Streetfight::InitializeConstants");
    if (!m_pStreetfight) {
        return false;
    }
    if (m_pStreetfight->m_bIgnorePrestige) {
        m_unPrestigeLevel = 0;
    }
    m_unUnderlord = m_pStreetfight->m_unUnderlord;
    return true;
}
