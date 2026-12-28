#pragma once
// src: RTTI .?AVCDynamicLight@@; schema CDynamicLight (0x650, base CBaseModelEntity); data description server.dll:0x8175c0;
//      public Source SDK game/server/dynamiclight.cpp.
#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

class CDynamicLight : public CBaseModelEntity {
public:
    void DynamicLightThink(); // server.dll:0x8184b0 (346 B)

    uint8_t m_ActualFlags; // +0x638
    uint8_t m_Flags;       // +0x639
    uint8_t m_LightStyle;  // +0x63a
    bool m_On;             // +0x63b
    float m_Radius;        // +0x63c
    int32_t m_Exponent;    // +0x640
    float m_InnerAngle;    // +0x644
    float m_OuterAngle;    // +0x648
    float m_SpotRadius;    // +0x64c
};
static_assert(offsetof(CDynamicLight, m_ActualFlags) == 0x638, "CDynamicLight::m_ActualFlags");
static_assert(sizeof(CDynamicLight) == 0x650, "CDynamicLight size");
