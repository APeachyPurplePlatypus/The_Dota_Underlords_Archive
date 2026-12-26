// src: client.dll:0xbc2400 (CUtlVector<ParticleControlPointInit_t>::AddToTail, 325 B, 7ch)
//      client.dll:0xbc45f0 (CParticlePropertyOffset::SetControlPointOffset, 315 B, 3ch)
//      client.dll:0xbc97f0 (CParticleMgrDiagnostics::DumpParticleEffectSystems, 251 B, 3ch)
// Reconstructed Source 2 client particleslib Phase 15 multi-chunk TU.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`).

#include "source2/particleslib_p15.h"

// src: client.dll:0xbc2400 (325 B, 7ch)
template int CUtlVector<ParticleControlPointInit_t>::AddToTail();

// src: client.dll:0xbc45f0 (315 B, 3ch)
void CParticlePropertyOffset::SetControlPointOffset(
    CNewParticleEffect* pEffect,
    int nControlPoint,
    const Vector& vecOffset
) {
    for (int i = 0; i < m_ParticleEffects.m_Size; ++i) {
        if (m_ParticleEffects.m_Memory.m_pMemory[i].m_pParticleEffect == pEffect) {
            ApplyControlPointOffset(m_ParticleEffects.m_Memory.m_pMemory[i], nControlPoint, vecOffset);
        }
    }
}

// src: client.dll:0xbc97f0 (251 B, 3ch)
void CParticleMgrDiagnostics::DumpParticleEffectSystems() {
    Msg("Particle Effect Systems:\n");
    int idx = 0;
    for (IParticleEffect* p = m_pEffectList; p != nullptr; p = p->m_pNext) {
        CNewParticleEffect* pEffect = static_cast<CNewParticleEffect*>(p);
        char szName[260];
        const char* pszName = "unknown";
        if (pEffect->m_pCollection) {
            uint64_t hRes = static_cast<IParticleCollectionDump*>(
                static_cast<void*>(pEffect->m_pCollection)
            )->GetResourceHandle().m_hResource;
            g_pParticleResourceSystem->GetResourceName(hRes, szName, 260);
            pszName = szName;
        }
        Msg(
            "%3d: NumActive: %3d, AutoBBox: %3s \"%s\" \n",
            idx,
            static_cast<IParticleCollectionDump*>(
                static_cast<void*>(pEffect->m_pCollection)
            )->GetNumActiveParticles(0),
            (pEffect->m_nFlags & 0x10) ? "on" : "off",
            pszName
        );
        ++idx;
    }
}
