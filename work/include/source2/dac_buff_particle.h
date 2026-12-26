#pragma once
// A particle effect that belongs to a modifier.
// src: schema CDAC_BuffParticle (0x0c); constructor values: schema class ops server.dll:0xb70c0 and vector growth 0xc39f0
#include <stddef.h>
#include <stdint.h>

#include "particle_index.h"

class ISchemaSystemTypeScope;

class CDAC_BuffParticle {
public:
    CDAC_BuffParticle()
        : m_iPriority(-1), m_bDestroyImmediatly(true), m_bStatusEffect(false), m_bHeroEffect(false), m_bOverheadEffectOffset(false) {}
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)

    ParticleIndex_t m_iIndex;     // +0x00
    int32_t m_iPriority;          // +0x04
    bool m_bDestroyImmediatly;    // +0x08
    bool m_bStatusEffect;         // +0x09
    bool m_bHeroEffect;           // +0x0a
    bool m_bOverheadEffectOffset; // +0x0b
};
static_assert(sizeof(CDAC_BuffParticle) == 0x0c, "CDAC_BuffParticle size");
