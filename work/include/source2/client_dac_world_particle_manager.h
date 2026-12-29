#pragma once
// src: RTTI (.?AVC_DACWorldParticleManager@@ in client.dll:0x6336b0)
// Canonical Source 2 C_DACWorldParticleManager header (reads gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"

class C_DACWorldParticleManager {
public:
    virtual ~C_DACWorldParticleManager() {}
    uint8_t m_Opaque08[0x10];                      // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque particle manager prefix before m_vecParticles (+0x18)
    CUtlVectorMemAlloc<uint32_t> m_vecParticles;   // +0x18..+0x30 (CEntityHandle indices)
    bool m_bActive;                                // +0x30
    bool m_bLowQuality;                            // +0x31
    bool m_bSynced;                                // +0x32

    void Shutdown();             // src: client.dll:0x6336b0
    void UpdateWorldParticles(); // src: RTTI C_DACWorldParticleManager vtable slot 22 (client.dll:0x633840, 288 B); guess: name
};
static_assert(offsetof(C_DACWorldParticleManager, m_vecParticles) == 0x18, "m_vecParticles");
static_assert(offsetof(C_DACWorldParticleManager, m_bActive) == 0x30, "m_bActive");
static_assert(offsetof(C_DACWorldParticleManager, m_bLowQuality) == 0x31, "m_bLowQuality");
static_assert(offsetof(C_DACWorldParticleManager, m_bSynced) == 0x32, "m_bSynced");
