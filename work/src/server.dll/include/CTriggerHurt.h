#pragma once
// src: RTTI (.?AVCTriggerHurt@@ in server.dll); schema (work/schemas/server.dll.json: CTriggerHurt 0x880 [14 fields],
//      base CBaseTrigger 0x7e0); str ("HurtThink", "RadiationThink", "NavThink", "m_flDamage", "m_thinkAlways");
//      datadesc registration at server.dll:0x970a98.
// Fields are declared up to the last one used (m_thinkAlways).
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_trigger.h"

class CTriggerHurt : public CBaseTrigger {
public:
    int32_t FUN_9723e0(float flPeriod); // src: server.dll:0x9723e0
    void NavThink();                    // server.dll:0x9721c0 (168 B)

    float m_flOriginalDamage;    // +0x7e0
    float m_flDamage;            // +0x7e4
    float m_flDamageCap;         // +0x7e8
    float m_flLastDmgTime;       // +0x7ec
    float m_flForgivenessDelay;  // +0x7f0
    uint32_t m_bitsDamageInflict; // +0x7f4
    uint32_t m_damageModel;      // +0x7f8
    uint32_t m_bNoDmgForce;      // +0x7fc
    Vector m_vDamageForce;       // +0x800
    bool m_thinkAlways;          // +0x80c
};
static_assert(offsetof(CTriggerHurt, m_vDamageForce) == 0x800, "CTriggerHurt::m_vDamageForce");
static_assert(offsetof(CTriggerHurt, m_thinkAlways) == 0x80c, "CTriggerHurt::m_thinkAlways");
