// src: RTTI (.?AVCGameRules@@ slot 80 -> server.dll:0x85ce70, 533 B;
//            .?AVCMultiplayRules@@ slot 80 -> server.dll:0x89acd0, 533 B);
//      public Source SDK game/shared/gamerules.cpp CGameRules::GetPlayerSpawnSpot
//      and game/shared/multiplay_gamerules.cpp CMultiplayRules::GetPlayerSpawnSpot.
//      Uses cross-FP LTCG with mathlib_vec_compare_precise.cpp (0x0b4970 QAngle::operator!=).

#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"

extern Vector vec3_origin;                         // src: server.dll:0x12557a0
extern QAngle vec3_angle;                          // src: server.dll:0x12557b0
bool operator!=(const QAngle& a, const QAngle& b); // src: server.dll:0x0b4970

NETWORK_VAR_CHANGER(CPlayerLocalData, m_vecPunchAngle)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_vecPunchAngleVel)

static constexpr int FIXANGLE_ABSOLUTE = 1; // public Source SDK shareddefs.h

static inline void SetEntityLocalOrigin(CBaseEntity* pEnt, const Vector& vecOrigin) {
    pEnt->m_pGameSceneNode->SetLocalOrigin(vecOrigin);
}

static inline const Vector& GetEntityAbsOrigin(const CBaseEntity* pEnt) {
    return pEnt->m_pGameSceneNode->GetAbsOrigin();
}

template <class Changer>
static inline void SetQAngleNetworkVar(QAngle& var, const QAngle& val) {
    QAngle tmp = val;
    if (var != tmp) {
        Changer::NetworkStateChanged(&var);
        var = tmp;
    }
}

// server.dll:0x85ce70 (533 B, CGameRules slot 80)
CBaseEntity* CGameRules::GetPlayerSpawnSpot(CBasePlayer* pPlayer) {
    CBaseEntity* pSpawnSpot = pPlayer->EntSelectSpawnPoint();
    if (!pSpawnSpot) {
        return nullptr;
    }

    const Vector& vecSpot = GetEntityAbsOrigin(pSpawnSpot);
    SetEntityLocalOrigin(pPlayer, Vector{ vecSpot.x, vecSpot.y, vecSpot.z + 1.0f });

    pPlayer->SetAbsVelocity(vec3_origin);
    pPlayer->SetLocalAngles(pSpawnSpot->GetLocalAngles());

    SetQAngleNetworkVar<CPlayerLocalData_NetworkVar_m_vecPunchAngle>(pPlayer->m_Local.m_vecPunchAngle, vec3_angle);
    SetQAngleNetworkVar<CPlayerLocalData_NetworkVar_m_vecPunchAngleVel>(pPlayer->m_Local.m_vecPunchAngleVel, vec3_angle);

    pPlayer->m_pl.v_angle = pSpawnSpot->GetLocalAngles();
    pPlayer->m_nSnapFixAngle = FIXANGLE_ABSOLUTE;
    return pSpawnSpot;
}

// server.dll:0x89acd0 (533 B, CMultiplayRules slot 80)
CBaseEntity* CMultiplayRules::GetPlayerSpawnSpot(CBasePlayer* pPlayer) {
    CBaseEntity* pSpawnSpot = CGameRules::GetPlayerSpawnSpot(pPlayer);
    return pSpawnSpot;
}
