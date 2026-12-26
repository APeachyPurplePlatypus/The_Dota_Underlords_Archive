// src: RTTI CBaseGameStats (server.dll vtable 0xf2b138); str "CBaseGameStats::Event_Shutdown [%dth session]\n",
//      "CBaseGameStats::Event_PlayerConnected [%s]\n",
//      "CBaseGameStats::Event_PlayerKilledOther [%s] killed [%s]\n", "CBaseGameStats::Event_WeaponFired [%s] %s weapon [%s]\n" ...;
//      public SDK gamestats.cpp (same bodies).
// Event_Shutdown (0x85fc40), Event_PlayerConnected (0x8606a0),
// Event_PlayerDisconnected (0x8606d0), Event_PlayerKilledOther (0x860700), Event_WeaponFired (0x860750),
// Event_WeaponHit (0x8607b0), Event_PlayerEnteredGodMode (0x860830), Event_PlayerEnteredNoClip (0x860860),
// Event_DecrementPlayerEnteredNoClip (0x860890).
// Recipe: game area, toolset 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_gamestats.h"

inline const char* EntityClassname(const CEntityInstance* pEnt)
{
    const char* psz = pEnt->m_pEntity->m_designerName;
    return psz ? psz : "";
}

void CBaseGameStats::Event_Shutdown()
{
    StatsLog("CBaseGameStats::Event_Shutdown [%dth session]\n", m_BasicStats.m_Summary.m_nCount);

    StatsLog("\n====================================================================\n\n");
}

void CBaseGameStats::Event_PlayerConnected(CBasePlayer* pBasePlayer)
{
    StatsLog("CBaseGameStats::Event_PlayerConnected [%s]\n", pBasePlayer->GetPlayerName());
}

void CBaseGameStats::Event_PlayerDisconnected(CBasePlayer* pBasePlayer)
{
    StatsLog("CBaseGameStats::Event_PlayerDisconnected [%s]\n", pBasePlayer->GetPlayerName());
}

void CBaseGameStats::Event_PlayerKilledOther(CBasePlayer* pAttacker, CBaseEntity* pVictim, const CTakeDamageInfo& info)
{
    StatsLog("CBaseGameStats::Event_PlayerKilledOther [%s] killed [%s]\n", pAttacker->GetPlayerName(), EntityClassname(pVictim));
}

void CBaseGameStats::Event_WeaponFired(CBasePlayer* pShooter, bool bPrimary, const char* pchWeaponName)
{
    StatsLog("CBaseGameStats::Event_WeaponFired [%s] %s weapon [%s]\n", pShooter->GetPlayerName(), bPrimary ? "primary" : "secondary", pchWeaponName);
}

void CBaseGameStats::Event_WeaponHit(CBasePlayer* pShooter, bool bPrimary, const char* pchWeaponName, const CTakeDamageInfo& info)
{
    StatsLog("CBaseGameStats::Event_WeaponHit [%s] %s weapon [%s] damage [%f]\n", pShooter->GetPlayerName(), bPrimary ? "primary" : "secondary", pchWeaponName, info.m_flDamage); // SDK info.GetDamage(), inline there (the load is hoisted above the GetPlayerName call)
}

void CBaseGameStats::Event_PlayerEnteredGodMode(CBasePlayer* pBasePlayer)
{
    StatsLog("CBaseGameStats::Event_PlayerEnteredGodMode [%s] entered GOD mode\n", pBasePlayer->GetPlayerName());
}

void CBaseGameStats::Event_PlayerEnteredNoClip(CBasePlayer* pBasePlayer)
{
    StatsLog("CBaseGameStats::Event_PlayerEnteredNoClip [%s] entered NOCLIPe\n", pBasePlayer->GetPlayerName());
}

void CBaseGameStats::Event_DecrementPlayerEnteredNoClip(CBasePlayer* pBasePlayer)
{
    StatsLog("CBaseGameStats::Event_DecrementPlayerEnteredNoClip [%s] decrementing NOCLIPe\n", pBasePlayer->GetPlayerName());
}
