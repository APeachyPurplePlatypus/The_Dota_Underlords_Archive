// src: RTTI (.?AVCParticleMgr@@, .?AVIParticleEffect@@, .?AVCNewParticleEffect@@, .?AVIParticlesLibHost@@ in client.dll)
// Reconstructed Source 2 client particleslib lifecycle and effect management TU:
//   - CNewParticleEffect::DecrementRefCount (client.dll:0xbc61b0, 51 B, exact-refs)
//   - CountParticleCollections              (client.dll:0xbc82a0, 72 B, exact-refs)
//   - CParticleMgr::UpdateSimulationTime    (client.dll:0xbc8c70, 50 B)
//   - CParticleMgr::RemoveEffect            (client.dll:0xbc8dc0, 113 B)
//   - CParticleMgr::Shutdown                (client.dll:0xbc98f0, 183 B, exact-refs)
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/particleslib.h"

int CountParticleCollections(IParticleCollection* pCollection) {
    int nCount = 1;
    for (IParticleCollection* pChild = pCollection->GetFirstChild(); pChild; pChild = pChild->GetNextSibling()) {
        nCount += CountParticleCollections(pChild);
    }
    return nCount;
}

void CNewParticleEffect::DecrementRefCount() {
    if (--m_nRefCount == 0 && (m_nFlags & 0x20) != 0 && m_pCollection->IsFinished()) {
        m_nFlags |= 2;
    }
}

void CParticleMgr::Shutdown() {
    while (m_pEffectList) {
        CNewParticleEffect* pNext = m_pEffectList->m_pNext;
        delete m_pEffectList;
        m_pEffectList = pNext;
    }
    if (m_pHost) {
        m_pHost->DestroyParticleSceneObject();
        m_pHost = nullptr;
    }
    if (m_pSimThreadPool) {
        m_pSimThreadPool->Stop(-1);
        DestroyThreadPool(m_pSimThreadPool);
        m_pSimThreadPool = nullptr;
    }
    if (m_pAsyncThreadPool) {
        m_pAsyncThreadPool->Stop(-1);
        DestroyThreadPool(m_pAsyncThreadPool);
        m_pAsyncThreadPool = nullptr;
    }
    m_bInitialized = false;
}

void CParticleMgr::UpdateSimulationTime() {
    g_pParticleSystemMgr->SetSimulationTime(m_pHost->GetSimTime());
}

void CParticleMgr::RemoveEffect(CNewParticleEffect* pEffect) {
    DetachParticleEffectSceneObjects(pEffect);
    if (pEffect->m_pPrev) {
        pEffect->m_pPrev->m_pNext = pEffect->m_pNext;
        if (pEffect->m_pNext) {
            pEffect->m_pNext->m_pPrev = pEffect->m_pPrev;
        }
    } else if (m_pEffectList == pEffect) {
        m_pEffectList = pEffect->m_pNext;
        if (m_pEffectList) {
            m_pEffectList->m_pPrev = nullptr;
        }
    }
    pEffect->m_pPrev = nullptr;
    pEffect->m_pNext = nullptr;
    pEffect->OnRemovedFromMgr();
}
