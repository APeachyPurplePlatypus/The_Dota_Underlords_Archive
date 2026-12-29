// src: RTTI (.?AVCBasePlayer@@ / .?AVCDACPlayer@@ vtable slot 520, server.dll:0x8f07b0, 610 B)
//      str ("CBasePlayer::ChangeTeam( %d ) - invalid team index.\n", "player_team", "userid", "team",
//           "oldteam", "disconnect", "autoteam", "silent", "name", "isbot")
//      public Source SDK game/server/player.cpp CBasePlayer::ChangeTeam(int, bool, bool)
// Area: engine | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include

#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/gameeventmanager.h"
#include "source2/interfaces/ivengineserver2.h"

extern CUtlVector<CTeam*> g_Teams; // src: server.dll:0x12872a8

static inline CTeam* GetGlobalTeam(int iIndex) {
    if (iIndex < 0 || iIndex >= g_Teams.Count()) {
        return nullptr;
    }
    return g_Teams[iIndex];
}

static inline int GetPlayerUserId(const CBasePlayer* pPlayer) {
    CEntityIndex nIndex = pPlayer->GetEntityIndex();
    return engine->GetPlayerUserId(nIndex.Get() - 1);
}

struct NetworkVar_m_iTeamNum {
    static void NetworkStateChanged(void* pVar) {
        NetworkVarStateChanged<CBaseEntity>(pVar, offsetof(CBaseEntity, m_iTeamNum), ChangeAccessorFieldPathIndex_t());
    }
};

// server.dll:0x8f07b0 (610 B)
void CBasePlayer::ChangeTeam(int iTeamNum, bool bAutoTeam, bool bSilent) {
    if (!GetGlobalTeam(iTeamNum)) {
        Warning("CBasePlayer::ChangeTeam( %d ) - invalid team index.\n", iTeamNum);
        return;
    }

    if (iTeamNum == m_iTeamNum) {
        return;
    }

    IGameEvent* event = g_pGameEventManager->CreateEvent("player_team");
    if (event) {
        event->SetInt("userid", GetPlayerUserId(this));
        event->SetInt("team", iTeamNum);
        event->SetInt("oldteam", m_iTeamNum);
        event->SetInt("disconnect", m_iConnected == 1);
        event->SetInt("autoteam", bAutoTeam);
        event->SetInt("silent", bSilent);
        if (m_iTeamNum == 0) {
            event->SetString("name", GetPlayerName());
        } else {
            event->SetString("name", "");
        }
        event->SetBool("isbot", !IsNetClient());
        g_pGameEventManager->FireEvent(event);
    }

    if (GetGlobalTeam(m_iTeamNum)) {
        GetGlobalTeam(m_iTeamNum)->RemovePlayer(this);
    }

    if (iTeamNum) {
        GetGlobalTeam(iTeamNum)->AddPlayer(this);
    }

    ClearLastKnownArea();
    reinterpret_cast<CNetworkVariableBase<uint8_t, NetworkVar_m_iTeamNum>&>(m_iTeamNum) = static_cast<uint8_t>(iTeamNum);
}
