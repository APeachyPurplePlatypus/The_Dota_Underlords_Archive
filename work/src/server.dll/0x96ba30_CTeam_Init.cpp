// src: RTTI (.?AVCTeam@@ slot 210 in server.dll:0x96ba30, 220 B);
//      public Source SDK game/server/team.cpp (CTeam::Init);
//      imp:tier0.dll!_V_strncpy.
#define GAME_DLL
#include "source2/server_entities.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int32_t nMaxLen); // src: imp:tier0.dll!_V_strncpy

struct TeamNameNetworkVar {
    static void NetworkStateChanged(void* pVar) {
        int16_t nInvalidPath = -1;
        reinterpret_cast<CTeam*>(static_cast<char*>(pVar) - offsetof(CTeam, m_szTeamname))
            ->NetworkStateChanged(offsetof(CTeam, m_szTeamname), -1,
                                  ChangeAccessorFieldPathIndex_t(nInvalidPath));
    }
};

struct TeamNameNetworkString {
    char m_Value[129];
    char* GetForModify() {
        TeamNameNetworkVar::NetworkStateChanged(this);
        return m_Value;
    }
};

struct TeamNumNetworkVar {
    static void NetworkStateChanged(void* pVar) {
        NetworkVarStateChanged<CBaseEntity>(pVar, offsetof(CBaseEntity, m_iTeamNum),
                                            ChangeAccessorFieldPathIndex_t());
    }
};

// server.dll:0x96ba30 (220 B)
void CTeam::Init(const char* pName, int iNumber) {
    InitializeSpawnpoints();
    InitializePlayers();
    m_iScore = 0;
    _V_strncpy(reinterpret_cast<TeamNameNetworkString*>(&m_szTeamname)->GetForModify(), pName, 129);
    *reinterpret_cast<CNetworkVariableBase<uint8_t, TeamNumNetworkVar>*>(&m_iTeamNum) =
        static_cast<uint8_t>(iNumber);
}
