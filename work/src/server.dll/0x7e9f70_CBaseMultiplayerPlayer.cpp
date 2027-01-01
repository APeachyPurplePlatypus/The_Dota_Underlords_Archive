// src: RTTI (.?AVCBaseMultiplayerPlayer@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_multiplayer_player.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CBaseMultiplayerPlayer methods (7 RVAs / 806 B):
//   SpeakConceptIfAllowedImpl (0x7e9e50, 130 B), SpeakConceptByIndex (0x7e9ee0, 130 B),
//   CanHearAndReadChatFrom (0x7e9f70, 80 B), CalculateTeamBalanceScore (0x7ea070, 203 B),
//   SpawnWithKV (0x7ea140, 103 B), FindResponseForConcept (0x813d90, 92 B),
//   SpeakConceptByName (0x813df0, 68 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_multiplayer_player.h"
#include "../../include/source2/tier1/keyvalues.h"

namespace {
inline float Mp_GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}
} // namespace

// server.dll:0x7e9e50 (130 B)
bool CBaseMultiplayerPlayer::SpeakConceptIfAllowedImpl(CMultiplayerConcept concept, int32_t bUnused, const char* pszModifiers, char* responseName, size_t responseNameSize, IRecipientFilter* filter) {
    (void)bUnused;
    if (!IsAlive()) {
        return false;
    }
    return SpeakConceptInternal(concept, pszModifiers, responseName, responseNameSize, filter);
}

// server.dll:0x7e9ee0 (130 B)
bool CBaseMultiplayerPlayer::SpeakConceptByIndex(int32_t iConcept, const char* pszModifiers, char* responseName, size_t responseNameSize, IRecipientFilter* filter) {
    m_iCurrentConcept = iConcept;
    return SpeakConceptIfAllowed(CMultiplayerConcept(g_pszMpConceptNames[iConcept]), 1, pszModifiers, responseName, responseNameSize, filter);
}

// server.dll:0x7e9f70 (80 B)
bool CBaseMultiplayerPlayer::CanHearAndReadChatFrom(CBasePlayer* pPlayer) {
    if (!pPlayer) {
        return m_iIgnoreGlobalChat != 1;
    }
    if (m_iIgnoreGlobalChat == 1) {
        return false;
    }
    if (m_iIgnoreGlobalChat == 2) {
        if (g_pMpGameRules->PlayerRelationship(this, pPlayer) != 1) {
            return false;
        }
    }
    return true;
}

// server.dll:0x7ea070 (203 B)
int32_t CBaseMultiplayerPlayer::CalculateTeamBalanceScore() {
    int32_t iScore = -static_cast<int32_t>(Mp_GetCurTime() - m_flConnectionTime);
    float flLastForced = m_flLastForcedChangeTeamTime;
    if (flLastForced > 0.0f && !((Mp_GetCurTime() - flLastForced) >= 300.0f)) {
        iScore -= 10000;
    }
    return iScore;
}

// server.dll:0x7ea140 (103 B)
void CBaseMultiplayerPlayer::SpawnWithKV(void* pKV) {
    m_pAchievementKV->Clear();
    Server_MpBaseSpawn(this, pKV);
    if (g_pMpEngine->GetAchievementMgr()) {
        g_pMpEngine->GetAchievementMgr()->OnPlayerSpawned(this);
    }
}

// server.dll:0x813d90 (92 B)
bool CBaseMultiplayerPlayer::FindResponseForConcept(CMultiplayerConcept concept, const char* pszModifiers, bool bFlag, void* pOut, void* pFilter) {
    return GetExpresser()->FindResponse(concept, pszModifiers, bFlag, pOut, pFilter);
}

// server.dll:0x813df0 (68 B)
bool CBaseMultiplayerPlayer::SpeakConceptByName(const char* pszConcept) {
    return SpeakConceptInternal(CMultiplayerConcept(pszConcept), nullptr, nullptr, 0, nullptr);
}
