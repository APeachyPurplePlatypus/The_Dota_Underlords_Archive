// src: client.dll:0xbc29c0 (CParticleProperty::ReplaceParticleEffectAttachment, 131 B, exact-refs)
//      client.dll:0xbc3e50 (ParticleEffectListVector_t::Remove, 232 B)
//      client.dll:0xbc4730 (CParticleProperty::SetControlPointOffset, 190 B, exact-refs)
//      client.dll:0xbc4a90 (CParticleProperty::StopEmissionAndDestroyImmediately, 462 B, 5ch)
// Reconstructed Source 2 client CParticleProperty attachment, control-point offset, and effect list TU.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include <string.h>

#include "source2/particleslib_prop.h"

static inline void SetEffectControlPointOffset(ParticleEffectList_t& entry, int nControlPoint, Vector vOffset) {
    for (int j = 0; j < entry.m_ControlPoints.m_Size; ++j) {
        ParticleControlPoint_t& cp = entry.m_ControlPoints.m_Memory[j];
        if (cp.m_nControlPoint == nControlPoint) {
            cp.m_matOffset.m_flMatVal[0][3] = vOffset.x;
            cp.m_matOffset.m_flMatVal[1][3] = vOffset.y;
            cp.m_matOffset.m_flMatVal[2][3] = vOffset.z;
        }
    }
}

void ParticleEffectListVector_t::Remove(int nElem) {
    m_Memory[nElem].~ParticleEffectList_t();
    int nNumToMove = m_Size - nElem - 1;
    if (nNumToMove > 0) {
        memmove(&m_Memory[nElem], &m_Memory[nElem + 1], static_cast<size_t>(nNumToMove) * sizeof(ParticleEffectList_t));
    }
    --m_Size;
}

void CParticleProperty::ReplaceParticleEffectAttachment(void* pEntity, int nOldAttachment, int nNewAttachment) {
    int nCount = m_ParticleEffects.m_Size;
    for (int i = 0; i < nCount; ++i) {
        ParticleEffectList_t& entry = m_ParticleEffects.m_Memory[i];
        int nCPs = entry.m_ControlPoints.m_Size;
        for (int j = 0; j < nCPs; ++j) {
            if (entry.m_ControlPoints.m_Memory[j].m_pEntity == pEntity &&
                entry.m_ControlPoints.m_Memory[j].m_nAttachment == nOldAttachment) {
                entry.m_ControlPoints.m_Memory[j].m_nAttachment = static_cast<uint8_t>(nNewAttachment);
            }
        }
    }
}

void CParticleProperty::SetControlPointOffset(CNewParticleEffect* pEffect, int nControlPoint, const Vector& vOffset) {
    for (int i = 0; i < m_ParticleEffects.m_Size; ++i) {
        if (m_ParticleEffects.m_Memory[i].m_pParticleEffect == pEffect) {
            SetEffectControlPointOffset(m_ParticleEffects.m_Memory[i], nControlPoint, vOffset);
        }
    }
}

// client.dll:0xbc4a90 (462 B, 5 chunks)
void CParticleProperty::StopEmissionAndDestroyImmediately(CNewParticleEffect* pEffect) {
    if (pEffect) {
        int nIdx = GetParticleEffectIndex(pEffect);
        if (nIdx != -1) {
            pEffect->m_pSceneObject = nullptr;
            m_ParticleEffects.Remove(nIdx);
            pEffect->m_pOwnerEntity = nullptr;
            pEffect->StopEmission(false, true, false, false);
            pEffect->MarkDestroyImmediately();
        }
    } else {
        for (int i = m_ParticleEffects.m_Size - 1; i >= 0; --i) {
            CNewParticleEffect* pCur = m_ParticleEffects.m_Memory[i].m_pParticleEffect;
            pCur->m_pSceneObject = nullptr;
            m_ParticleEffects.Remove(i);
            pCur->m_pOwnerEntity = nullptr;
            pCur->StopEmission(false, true, false, false);
            pCur->MarkDestroyImmediately();
        }
    }
}
