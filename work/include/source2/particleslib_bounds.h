#pragma once
// Standalone Source 2 client CNewParticleEffect bounds query declarations.
// src: RTTI (.?AVCNewParticleEffect@@ in client.dll); public/particles/particles.h (CParticleCollection);
//      verified against client.dll:0xbc5e80 (CNewParticleEffect::GetBounds, 224 B).
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`; reads particleslib.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/particleslib.h"

extern ParticleBoundsVec3 g_vParticleVec3Origin; // src: client.dll:0x111d0b0 (vec3_origin)

// src: public/particles/particles.h (CParticleCollection bounds slots 35..48 now directly on IParticleCollection)
class IParticleCollectionBounds : public IParticleCollection {};

// src: client.dll:0xbc5e80 (CNewParticleEffect::GetBounds, 224 B)
class CNewParticleEffectBounds : public CNewParticleEffect {
public:
    void GetBounds(ParticleBoundsVec3& mins, ParticleBoundsVec3& maxs) const;
};
