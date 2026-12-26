#pragma once
// src: RTTI (.?AVCPortraitBackgroundParticleModifier@@ in client.dll:0x8e6510)
//      imp:tier0.dll!V_GetFileExtension, Warning
//      str "Attempted to find unknown particle system \"%s\"\n" @ 0xe8d3b8
// Canonical Source 2 CPortraitBackgroundParticleModifier header (reads client_particle_modifier.h).

#include <stddef.h>
#include <stdint.h>

#include "client_particle_modifier.h"

class CPortraitBackgroundParticleModifier {
public:
    uint64_t m_nReserved00;        // +0x00
    const char* m_pszParticleName; // +0x08

    void Precache(CParticleModPrecacheCtx* pCtx); // src: client.dll:0x8e6510
};
static_assert(offsetof(CPortraitBackgroundParticleModifier, m_pszParticleName) == 0x08, "CPortraitBackgroundParticleModifier::m_pszParticleName");
