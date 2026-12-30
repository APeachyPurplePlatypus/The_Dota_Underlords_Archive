// src: RTTI (.?AVCLagCompensationManager@@, .?AVCDefaultLagCompensation@@ in server.dll);
//      str ("CDefaultLagCompensation::CDefaultLagCompensation",
//           "C:\buildworker\dac_rel_win64\build\src\game\server\player_lagcompensation.cpp",
//           "CLagCompensationManager::StartLagCompensation with NULL CUserCmd!!!\n");
//      public Source SDK game/server/player_lagcompensation.cpp CLagCompensationManager::StartLagCompensation.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_default_lag_compensation.h"

// server.dll:0x8f87d0 (430 B)
void CLagCompensationManager::StartLagCompensation(
    CBasePlayer* player,
    LagCompensationType lagCompensationType,
    const Vector& weaponPos,
    const QAngle& weaponAngles,
    float weaponRange) {
    CDefaultLagCompensation lagComp(player, weaponPos, weaponAngles, weaponRange);
    StartLagCompensation(player, lagCompensationType, &lagComp);
}
