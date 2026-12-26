// src: client.dll:0xbc5e80 (CNewParticleEffect::GetBounds, 224 B)
// Reconstructed Source 2 client CNewParticleEffect bounds query TU.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/particleslib_bounds.h"

static inline void ParticleBoundsSub(
    const ParticleBoundsVec3& a, const ParticleBoundsVec3& b, ParticleBoundsVec3& out)
{
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
}

// src: client.dll:0xbc5e80 (224 B)
void CNewParticleEffectBounds::GetBounds(ParticleBoundsVec3& mins, ParticleBoundsVec3& maxs) const {
    if (!static_cast<IParticleCollectionBounds*>(m_pCollection)->IsBoundsValid()) {
        mins = g_vParticleVec3Origin;
        maxs = mins;
    } else {
        const ParticleBoundsVec3& vSortOrigin = *reinterpret_cast<const ParticleBoundsVec3*>(m_vSortOrigin);
        ParticleBoundsSub(
            static_cast<IParticleCollectionBounds*>(m_pCollection)->GetBoundsMin(), vSortOrigin, mins);
        ParticleBoundsSub(
            static_cast<IParticleCollectionBounds*>(m_pCollection)->GetBoundsMax(), vSortOrigin, maxs);
    }
}
