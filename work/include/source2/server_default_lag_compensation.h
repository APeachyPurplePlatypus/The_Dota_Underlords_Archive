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

// ---- CDefaultLagCompensation (server.dll:0x8f8710) ----
class CDefaultLagCompensation {
public:
    virtual ~CDefaultLagCompensation();
    bool IsEntityInViewCone(CBaseEntity* pEntity); // server.dll:0x8f8710 (169 B)

    void* m_pSystemNext;          // +0x08
    CBaseEntity* m_pCurrentPlayer;// +0x10
    Vector m_vViewOrigin;         // +0x18..+0x24
    QAngle m_angViewAngles;       // +0x24..+0x30
};
static_assert(offsetof(CDefaultLagCompensation, m_vViewOrigin) == 0x18, "CDefaultLagCompensation::m_vViewOrigin");
static_assert(offsetof(CDefaultLagCompensation, m_angViewAngles) == 0x24, "CDefaultLagCompensation::m_angViewAngles");
