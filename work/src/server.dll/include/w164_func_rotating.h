#pragma once
// src: RTTI CFuncRotating; schema (work/schemas/server.dll.json: CFuncRotating 0x6a0 [14 fields], base CBaseModelEntity 0x638)
// Own declaration up to m_flTargetSpeed with the debug-overlay override (the shared server_func_rotating.h is frozen).
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_info_visibility_box.h"

class CFuncRotating : public CBaseModelEntity {
public:
    Vector m_vecMoveAng;    // +0x638
    float m_flFanFriction;  // +0x644
    float m_flAttenuation;  // +0x648
    float m_flVolume;       // +0x64c
    float m_flTargetSpeed;  // +0x650

    // Scales a rotation speed by the active move axis (first non-zero component).
    float GetMoveSpeed(float flSpeed) {
        if (m_vecMoveAng.x != 0.0f)
            return flSpeed * m_vecMoveAng.x;
        if (m_vecMoveAng.y != 0.0f)
            return flSpeed * m_vecMoveAng.y;
        return flSpeed * m_vecMoveAng.z;
    }
    int32_t DrawDebugTextOverlays(uint64_t nFlags, uint32_t nDebugBits); // server.dll:0x7f9920
};
static_assert(offsetof(CFuncRotating, m_vecMoveAng) == 0x638, "CFuncRotating::m_vecMoveAng");
static_assert(offsetof(CFuncRotating, m_flTargetSpeed) == 0x650, "CFuncRotating::m_flTargetSpeed");
