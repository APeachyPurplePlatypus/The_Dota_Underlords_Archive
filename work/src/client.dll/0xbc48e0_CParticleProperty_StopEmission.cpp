// src: RTTI (.?AVCParticleProperty@@, .?AVCNewParticleEffect@@ in client.dll);
//      public Source SDK public/particle_property.h (CParticleProperty::StopEmission);
//      global g_pParticleSystemMgr (client.dll:0x111be08);
//      verified against client.dll:0xbc48e0 (422 B, 5ch).
// Reconstructed Source 2 client CParticleProperty::StopEmission.

#include "source2/particleslib_bounds.h"
#include "source2/particleslib_prop.h"

// client.dll:0xbc48e0 (422 B, 5 chunks)
void CParticleProperty::StopEmission(
    CNewParticleEffect* pEffect, bool bWakeOnStop, bool bDestroyAsleep, bool bForceRemoveInstantly, bool bPlayEndCap) {
    if (pEffect) {
        int nIdx = GetParticleEffectIndex(pEffect);
        if (nIdx != -1) {
            pEffect->StopEmission(false, bForceRemoveInstantly, bWakeOnStop, bPlayEndCap);
        }
    } else {
        float flCurTime = g_pParticleSystemMgr->GetCurrentSimulationTime();
        for (int i = m_ParticleEffects.m_Size - 1; i >= 0; --i) {
            CNewParticleEffect* pCur = m_ParticleEffects.m_Memory[i].m_pParticleEffect;
            bool bDestroy = bForceRemoveInstantly ||
                (bDestroyAsleep && flCurTime >= static_cast<IParticleCollectionBounds*>(pCur->m_pCollection)->GetNextSleepTime());
            pCur->StopEmission(false, bDestroy, !bDestroy && bWakeOnStop, bPlayEndCap);
            if (bDestroy) {
                pCur->m_pOwnerEntity = nullptr;
                pCur->m_pSceneObject = nullptr;
                m_ParticleEffects.Remove(i);
            }
        }
    }
}
