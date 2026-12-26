// src: client.dll:0xbc3de0 (CParticlePropertyOps::SetDormantAll, 97 B, 3ch)
//      client.dll:0xbc4080 (CParticlePropertyOps::ReplaceEffect, 200 B, 3ch)
//      client.dll:0xbc4c60 (CParticlePropertyOps::StopEffectsForEntity, 160 B, 3ch)
//      client.dll:0xbc6020 (CParticleCallbackBlockVector::Purge, 231 B, 3ch)
//      client.dll:0xbc6110 (CNewParticleEffectBoundsUpdate::UpdateBounds, 153 B, 3ch, exact-refs)
// Reconstructed Source 2 client particleslib Phase 13 multi-chunk TU.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/particleslib_p13.h"

// src: client.dll:0xbc3de0 (97 B, 3ch)
void CParticlePropertyOps::SetDormantAll(bool bDormant) {
    int nCount = m_ParticleEffects.m_Size;
    for (int i = 0; i < nCount; ++i) {
        static_cast<CNewParticleEffectOps*>(m_ParticleEffects.m_Memory.m_pMemory[i].m_pParticleEffect)->SetDormantState(bDormant);
    }
}

// src: client.dll:0xbc4080 (200 B, 3ch)
void CParticlePropertyOps::ReplaceEffect(CNewParticleEffectOps* pOld, CNewParticleEffectOps* pNew) {
    int nCount = m_ParticleEffects.m_Size;
    for (int i = 0; i < nCount; ++i) {
        if (pOld == m_ParticleEffects.m_Memory.m_pMemory[i].m_pParticleEffect) {
            pOld->m_pSceneObject = nullptr;
            *reinterpret_cast<CNewParticleEffectSmartPtr*>(&m_ParticleEffects.m_Memory.m_pMemory[i].m_pParticleEffect) = pNew;
            pNew->m_pSceneObject = this;
            UpdateControlPoints(&m_ParticleEffects.m_Memory.m_pMemory[i], true, -1);
        }
    }
}

// src: client.dll:0xbc4c60 (160 B, 3ch)
void CParticlePropertyOps::StopEffectsForEntity(void* pEntity, bool bImmediate) {
    int nCount = m_ParticleEffects.m_Size;
    for (int i = 0; i < nCount; ++i) {
        ParticleEffectList_t* pEntry = &m_ParticleEffects.m_Memory.m_pMemory[i];
        for (int j = 0; j < pEntry->m_ControlPoints.m_Size; ++j) {
            if (pEntry->m_ControlPoints.m_Memory.m_pMemory[j].m_pEntity == pEntity) {
                static_cast<CNewParticleEffectOps*>(pEntry->m_pParticleEffect)->StopEmissionFlags(false, bImmediate, false, true);
                break;
            }
        }
    }
}

// src: client.dll:0xbc6020 (231 B, 3ch)
void CParticleCallbackBlockVector::Purge() {
    RemoveAll();
    m_Memory.Purge();
}

// src: client.dll:0xbc6110 (153 B, 3ch, exact-refs)
bool CNewParticleEffectBoundsUpdate::UpdateBounds() {
    static_cast<IParticleCollectionBoundsUpdate*>(m_pCollection)->RecomputeBounds();
    if (!static_cast<IParticleCollectionBoundsUpdate*>(m_pCollection)->IsBoundsValid()) {
        Vector vOrigin = *reinterpret_cast<const Vector*>(m_vSortOrigin);
        IParticleCollectionBoundsUpdate* pCol = static_cast<IParticleCollectionBoundsUpdate*>(m_pCollection);
        pCol->SetBoundsMinValue(vOrigin);
        pCol->SetBoundsMaxValue(vOrigin);
        return false;
    }
    return true;
}
