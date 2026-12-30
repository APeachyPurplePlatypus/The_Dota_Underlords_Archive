#pragma once
// src: RTTI (.?AVCDefaultLagCompensation@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x8f8710 (169 B);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDefaultLagCompensation header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "interfaces/ivengineserver2.h"
#include "server_lag_compensation.h"
#include "tier1/bitvec_fixed.h"

bool Server_IsSphereInCone(
    const Vector& vCenter,
    float flRadius,
    const Vector& vConeOrigin,
    const Vector& vConeForward,
    float flSinAngle,
    float flCosAngle); // src: server.dll:0xb95660

// ---- CDefaultLagCompensation (server.dll:0x8f8660, 0x8f8710, ctor inlined in 0x8f87d0) ----
class CDefaultLagCompensation : public ILagCompensation {
public:
    bool ShouldLagCompensateEntity(CBaseEntity* pEntity) override; // slot 0: server.dll:0x8f8660 (172 B); guess: name
    float GetTargetTime() override;                                // slot 2: server.dll:0x8f87c0
    bool IsEntityInViewCone(CBaseEntity* pEntity);                 // server.dll:0x8f8710 (169 B)

    inline CDefaultLagCompensation(
        CBasePlayer* pPlayer,
        const Vector& vViewOrigin,
        const QAngle& angViewAngles,
        float flWeaponRange)
        : m_pUserCmd(static_cast<const CUserCmd*>(pPlayer->m_pCurrentCommand)) {
        if (!m_pUserCmd) {
            UTL_ERROR(
                "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\player_lagcompensation.cpp",
                0x150,
                "CDefaultLagCompensation::CDefaultLagCompensation",
                "CLagCompensationManager::StartLagCompensation with NULL CUserCmd!!!\n");
        }
        m_pCurrentPlayer = pPlayer;
        m_vViewOrigin = vViewOrigin;
        m_angViewAngles = angViewAngles;
        m_flMaxDistance = flWeaponRange;
        CEntityIndex nPlayer = pPlayer->GetEntityIndex();
        m_pEntityTransmitBits = static_cast<const CFixedBitVec<16384>*>(
            engine->GetEntityTransmitBitsForClient(nPlayer.Get()));
        m_flTargetTime = lagcompensation->GetTargetTime(m_pCurrentPlayer);
    }

    const CUserCmd* m_pUserCmd;                         // +0x08 (passed as pCmd to WantsLagCompensationOnEntity)
    CBasePlayer* m_pCurrentPlayer;                      // +0x10
    Vector m_vViewOrigin;                               // +0x18..+0x24
    QAngle m_angViewAngles;                             // +0x24..+0x30
    float m_flMaxDistance;                              // +0x30 (0.0f disables distance check; otherwise +1024.0f)
    float m_flTargetTime;                               // +0x34
    const CFixedBitVec<16384>* m_pEntityTransmitBits;   // +0x38 (passed as pEntityTransmitBits to WantsLagCompensationOnEntity)
};
static_assert(offsetof(CDefaultLagCompensation, m_vViewOrigin) == 0x18, "CDefaultLagCompensation::m_vViewOrigin");
static_assert(offsetof(CDefaultLagCompensation, m_angViewAngles) == 0x24, "CDefaultLagCompensation::m_angViewAngles");
static_assert(offsetof(CDefaultLagCompensation, m_flMaxDistance) == 0x30, "CDefaultLagCompensation::m_flMaxDistance");
static_assert(offsetof(CDefaultLagCompensation, m_flTargetTime) == 0x34, "CDefaultLagCompensation::m_flTargetTime");
static_assert(offsetof(CDefaultLagCompensation, m_pEntityTransmitBits) == 0x38, "CDefaultLagCompensation::m_pEntityTransmitBits");
static_assert(sizeof(CDefaultLagCompensation) == 0x40, "CDefaultLagCompensation size");
