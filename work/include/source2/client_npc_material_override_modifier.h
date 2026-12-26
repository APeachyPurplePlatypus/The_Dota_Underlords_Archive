#pragma once
// src: RTTI (.?AVCNPCMaterialOverrideModifier@@ in client.dll:0x8e6820)
//      imp:tier0.dll!V_GetFileExtension, Warning
//      str "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n" @ 0xe8d370
// Canonical Source 2 CNPCMaterialOverrideModifier header (reads client_particle_modifier.h).

#include <stddef.h>
#include <stdint.h>

#include "client_particle_modifier.h"

class CNPCMaterialOverrideModifier {
public:
    uint8_t m_Opaque00[0x10];      // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque modifier prefix before m_pszMaterialPath (+0x10)
    const char* m_pszMaterialPath; // +0x10

    void Precache(CParticleModPrecacheCtx* pCtx); // src: client.dll:0x8e6820
};
static_assert(offsetof(CNPCMaterialOverrideModifier, m_pszMaterialPath) == 0x10, "CNPCMaterialOverrideModifier::m_pszMaterialPath");
