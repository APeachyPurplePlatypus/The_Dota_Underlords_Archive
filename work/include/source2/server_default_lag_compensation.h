#pragma once
// src: RTTI (.?AVCDefaultLagCompensation@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x8f8710 (169 B);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDefaultLagCompensation header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

bool Server_IsSphereInCone(
    const Vector& vCenter,
    float flRadius,
    const Vector& vConeOrigin,
    const Vector& vConeForward,
    float flSinAngle,
    float flCosAngle); // src: server.dll:0xb95660

// ---- CDefaultLagCompensation (server.dll:0x8f8660, 0x8f8710) ----
class CDefaultLagCompensation {
public:
    virtual bool ShouldLagCompensateEntity(CBaseEntity* pEntity); // slot 0: server.dll:0x8f8660 (172 B); guess: name
    virtual ~CDefaultLagCompensation();
    bool IsEntityInViewCone(CBaseEntity* pEntity); // server.dll:0x8f8710 (169 B)

    const CUserCmd* m_pUserCmd;          // +0x08 (passed as pCmd to WantsLagCompensationOnEntity)
    CBasePlayer* m_pCurrentPlayer;       // +0x10
    Vector m_vViewOrigin;                // +0x18..+0x24
    QAngle m_angViewAngles;              // +0x24..+0x30
    float m_flMaxDistance;               // +0x30 (0.0f disables distance check; otherwise +1024.0f)
    uint32_t m_nReserved34;              // +0x34
    const CFixedBitVec<16384>* m_pEntityTransmitBits;   // +0x38 (passed as pEntityTransmitBits to WantsLagCompensationOnEntity)
};
static_assert(offsetof(CDefaultLagCompensation, m_vViewOrigin) == 0x18, "CDefaultLagCompensation::m_vViewOrigin");
static_assert(offsetof(CDefaultLagCompensation, m_angViewAngles) == 0x24, "CDefaultLagCompensation::m_angViewAngles");
static_assert(offsetof(CDefaultLagCompensation, m_flMaxDistance) == 0x30, "CDefaultLagCompensation::m_flMaxDistance");
static_assert(offsetof(CDefaultLagCompensation, m_pEntityTransmitBits) == 0x38, "CDefaultLagCompensation::m_pEntityTransmitBits");
