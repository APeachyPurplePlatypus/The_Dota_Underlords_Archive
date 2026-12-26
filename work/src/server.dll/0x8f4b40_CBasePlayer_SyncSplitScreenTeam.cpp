// src: str "Forcing split screen player onto team %s\n" / "UNKNOWN TEAM"; guess: the function name
#define GAME_DLL
#include "source2/server_entity_handle_lookup.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg
extern CUtlVector<CTeam*> g_Teams;                                // src: server.dll:0x12872a8

inline CTeam* GetGlobalTeam(int iIndex) {
    if (iIndex < 0 || iIndex >= g_Teams.Count())
        return nullptr;
    return g_Teams[iIndex];
}

// server.dll:0x8f4b40 (279 B)
bool CBasePlayer::SyncSplitScreenTeam() {
    if (!g_pGameRules->ForcesSplitScreenPlayersOntoOwnerTeam())
        return false;

    if (!m_bSplitScreenPlayer)
        return false;

    CBasePlayer* pOwner = static_cast<CBasePlayer*>(EntityInstanceFromHandle(g_pEntityList, m_hSplitOwner));
    if (!pOwner)
        return false;

    int nOwnerTeam = pOwner->m_iTeamNum;
    if (nOwnerTeam == 0 || nOwnerTeam == 1)
        return false;

    if (m_iTeamNum == nOwnerTeam)
        return false;

    CTeam* pTeam = GetGlobalTeam(nOwnerTeam);
    const char* pszTeamName = pTeam ? pTeam->GetName() : "UNKNOWN TEAM";

    static int s_nWarnCount = 0;
    if (s_nWarnCount < 10) {
        ++s_nWarnCount;
        Msg("Forcing split screen player onto team %s\n", pszTeamName);
    }
    ForceSplitScreenTeam(nOwnerTeam);
    return true;
}
