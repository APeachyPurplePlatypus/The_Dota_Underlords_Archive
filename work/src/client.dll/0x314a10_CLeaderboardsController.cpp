// src: RTTI .?AV?$CCallResult@VCLeaderboardsController@@...; imp:steam_api64.dll!SteamAPI_RegisterCallResult, SteamAPI_UnregisterCallResult;
//      event "SteamLeaderboardUpdated" (type client.dll:0x10ae1c0)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_leaderboards.h"
#include "source2/panorama_event_parse.h"

// guess: class shape, as in 0x314610_SteamLeaderboardUpdated_MakeEvent.cpp
class SteamLeaderboardUpdated {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10ae1c0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* pszName) { // client.dll:0x314610
        return new panorama::CUIEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, pszName);
    }
};

// client.dll:0x314a10 (403 B)
void CLeaderboardsController::OnLeaderboardFound(LeaderboardFindResult_t* pResult, bool bIOFailure) {
    if (pResult->m_bLeaderboardFound && !bIOFailure) {
        const char* pszName = SteamUserStats()->GetLeaderboardName(pResult->m_hSteamLeaderboard);
        int i = m_mapLeaderboards.Find(pszName);
        if (i != m_mapLeaderboards.InvalidIndex()) {
            Leaderboard_t* pLeaderboard = m_mapLeaderboards[i];
            pLeaderboard->m_hLeaderboard = pResult->m_hSteamLeaderboard;

            ELeaderboardDataRequest eRequest = m_bGlobal ? k_ELeaderboardDataRequestGlobal : k_ELeaderboardDataRequestFriends;
            int nRangeEnd;
            if (m_bGlobal && m_bAroundUser) {
                nRangeEnd = 50;
                eRequest = k_ELeaderboardDataRequestGlobalAroundUser;
            } else {
                nRangeEnd = m_bGlobal ? 100 : 0;
            }
            int nRangeStart = -50;
            if (eRequest != k_ELeaderboardDataRequestGlobalAroundUser)
                nRangeStart = 0;
            uint64_t hCall = SteamUserStats()->DownloadLeaderboardEntries(pLeaderboard->m_hLeaderboard, eRequest, nRangeStart, nRangeEnd);
            pLeaderboard->m_CallResult.Set(hCall, this, &CLeaderboardsController::OnScoresDownloaded);
        }
    }

    for (int i = m_vecFindCalls.Count() - 1; i >= 0; --i) {
        if (!m_vecFindCalls[i]->IsActive()) {
            delete m_vecFindCalls[i];
            m_vecFindCalls.FastRemove(i);
        }
    }
}

// client.dll:0x314bb0 (509 B)
void CLeaderboardsController::OnScoresDownloaded(LeaderboardScoresDownloaded_t* pResult, bool bIOFailure) {
    if (!pResult || bIOFailure)
        return;
    const char* pszName = SteamUserStats()->GetLeaderboardName(pResult->m_hSteamLeaderboard);
    int iLeaderboard = m_mapLeaderboards.Find(pszName);
    if (iLeaderboard == m_mapLeaderboards.InvalidIndex())
        return;
    Leaderboard_t* pLeaderboard = m_mapLeaderboards[iLeaderboard];
    pLeaderboard->m_vecEntries.RemoveAll();
    for (int i = 0; i < pResult->m_cEntryCount; ++i) {
        LeaderboardEntry_t steamEntry;
        int32_t details[64];
        SteamUserStats()->GetDownloadedLeaderboardEntry(pResult->m_hSteamLeaderboardEntries, i, &steamEntry, details, 64);
        Entry_t* pEntry = pLeaderboard->m_vecEntries.AddToTailGetPtr();
        pEntry->m_steamID = steamEntry.m_steamIDUser;
        pEntry->m_nGlobalRank = steamEntry.m_nGlobalRank;
        pEntry->m_nScore = steamEntry.m_nScore;
        pEntry->m_vecDetails.AddMultipleToTail(steamEntry.m_cDetails, details);
    }
    pLeaderboard->m_bDownloaded = true;
    panorama::UIEngine()->DispatchEvent(SteamLeaderboardUpdated::MakeEvent(nullptr, pszName));
}

// client.dll:0x3150b0 (409 B): puts the score into the downloaded list, which is sorted from high to low.
void CLeaderboardsController::SetScore(const char* pszName, CSteamID steamID, int nScore) {
    RequestLeaderboard(pszName, false);
    Leaderboard_t* pLeaderboard = m_mapLeaderboards[m_mapLeaderboards.Find(pszName)];
    for (int i = 0; i < pLeaderboard->m_vecEntries.Count(); ++i) {
        if (pLeaderboard->m_vecEntries[i].m_steamID == steamID) {
            pLeaderboard->m_vecEntries.Remove(i);
            break;
        }
    }
    int iInsert = 0;
    while (iInsert < pLeaderboard->m_vecEntries.Count() && nScore < pLeaderboard->m_vecEntries[iInsert].m_nScore)
        ++iInsert;
    Entry_t& entry = pLeaderboard->m_vecEntries[pLeaderboard->m_vecEntries.InsertBefore(iInsert)];
    entry.m_steamID = steamID;
    entry.m_nGlobalRank = 0;
    entry.m_nScore = nScore;
}

// src: CUtlVector<CLeaderboardsController::Entry_t>::InsertBefore client.dll:0x317070: called by SetScore (client.dll:0x3150b0).
