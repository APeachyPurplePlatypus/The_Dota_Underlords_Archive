#pragma once
// src: RTTI (.?AVCDAC_Client_CombatIncident@@);
//      disasm client.dll:0x6416d0 (62 B, sizeof 0x38, cat=game) & Cleanup client.dll:0x641d20 (522 B).
// Source 2 client CDAC_Client_CombatIncident header.

#include <stddef.h>
#include <stdint.h>

class CDAC_Client_CombatIncident {
public:
    uint8_t m_OpaqueHead[0x0c];  // +0x08..+0x14 // RULE-EXCEPTION: filler-member, opaque combat incident prefix before m_nSourceEntIndex (+0x14)
    int32_t m_nSourceEntIndex;   // +0x14
    int32_t m_nTargetEntIndex;   // +0x18
    uint8_t m_OpaqueMid[0x14];   // +0x1c..+0x30 // RULE-EXCEPTION: filler-member, opaque combat incident state before m_pParticleEffect (+0x30)
    void* m_pParticleEffect;     // +0x30

    void Cleanup();
    CDAC_Client_CombatIncident();
    virtual ~CDAC_Client_CombatIncident() {
        Cleanup();
    }
};
static_assert(offsetof(CDAC_Client_CombatIncident, m_nSourceEntIndex) == 0x14, "m_nSourceEntIndex");
static_assert(offsetof(CDAC_Client_CombatIncident, m_nTargetEntIndex) == 0x18, "m_nTargetEntIndex");
static_assert(offsetof(CDAC_Client_CombatIncident, m_pParticleEffect) == 0x30, "m_pParticleEffect");
static_assert(sizeof(CDAC_Client_CombatIncident) == 0x38, "CDAC_Client_CombatIncident size");
