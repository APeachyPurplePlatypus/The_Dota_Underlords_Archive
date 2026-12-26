// src: client.dll:0xbc3f40 (CParticlePropertyDetach::RemoveControlPoint, 306 B, 3ch)
//      client.dll:0xbc47f0 (CParticlePropertyTransform::SetControlPointOffsetAndAngles, 240 B, 3ch)
//      client.dll:0xbc8cc0 (CParticleMgrCleanup::RemoveEffectsByDef, 247 B, 3ch, exact-refs)
// Reconstructed Source 2 client particleslib Phase 14 multi-chunk TU.
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`).

#include <string.h>

#include "source2/particleslib_p14.h"

static inline void RemoveControlPointSlotElem(ParticleControlPointSlotVec_t& vec, int nElem) {
    int nMove = vec.m_Size - nElem - 1;
    if (nMove > 0) {
        memmove(
            &vec.m_Memory.m_pMemory[nElem],
            &vec.m_Memory.m_pMemory[nElem + 1],
            static_cast<size_t>(nMove) * sizeof(ParticleControlPointSlot_t)
        );
    }
    --vec.m_Size;
}

// src: client.dll:0xbc3f40 (306 B, 3ch)
void CParticlePropertyDetach::RemoveControlPoint(CNewParticleEffect* pEffect, int nControlPoint) {
    for (int i = 0; i < m_Size; ++i) {
        ParticleEffectEntrySlot_t& entry = m_Memory.m_pMemory[i];
        if (entry.m_pParticleEffect == pEffect) {
            for (int j = 0; j < entry.m_ControlPoints.m_Size; ++j) {
                ParticleControlPointSlot_t& cp = entry.m_ControlPoints.m_Memory.m_pMemory[j];
                if (cp.m_nControlPoint == nControlPoint) {
                    if (cp.m_pEntity) {
                        cp.m_nFlags |= 1;
                        cp.m_pEntity = nullptr;
                    }
                    cp.m_nAttachType = 8;
                    SetIdentityMatrix(cp.m_matOffset);
                    UpdateControlPoints(&entry, true, j);
                    RemoveControlPointSlotElem(entry.m_ControlPoints, j);
                    --j;
                }
            }
        }
    }
}

static inline void ApplyControlPointTransform(ParticleEffectList_t& entry, int nControlPoint, Vector vOffset, QAngle qAngles) {
    for (int j = 0; j < entry.m_ControlPoints.m_Size; ++j) {
        if (entry.m_ControlPoints.m_Memory.m_pMemory[j].m_nControlPoint == nControlPoint) {
            AngleMatrix(qAngles, vOffset, entry.m_ControlPoints.m_Memory.m_pMemory[j].m_matOffset);
        }
    }
}

// src: client.dll:0xbc47f0 (240 B, 3ch)
void CParticlePropertyTransform::SetControlPointOffsetAndAngles(
    CNewParticleEffect* pEffect,
    int nControlPoint,
    const Vector& vOffset,
    const QAngle& qAngles
) {
    for (int i = 0; i < m_ParticleEffects.m_Size; ++i) {
        if (m_ParticleEffects.m_Memory.m_pMemory[i].m_pParticleEffect == pEffect) {
            ApplyControlPointTransform(m_ParticleEffects.m_Memory.m_pMemory[i], nControlPoint, vOffset, qAngles);
        }
    }
}

// src: client.dll:0xbc8cc0 (247 B, 3ch, exact-refs)
void CParticleMgrCleanup::RemoveEffectsByDef(void* pDef) {
    CParticleEffectListNode* pCur = m_pFirstEffect;
    while (pCur) {
        CParticleEffectListNode* pNext = pCur->m_pNext;
        if (!pDef || !pCur->GetDef() || pCur->GetDef()->m_pOwnerDef == pDef) {
            m_pListener->OnEffectRemoved(pCur);
            static_cast<CParticleCallbackList*>(static_cast<void*>(pCur))->FlushCallbacks();
            if (pCur->m_pPrev) {
                pCur->m_pPrev->m_pNext = pCur->m_pNext;
                if (pCur->m_pNext) {
                    pCur->m_pNext->m_pPrev = pCur->m_pPrev;
                }
            } else if (m_pFirstEffect == pCur) {
                CParticleEffectListNode* pNewHead = pCur->m_pNext;
                m_pFirstEffect = pNewHead;
                if (pNewHead) {
                    pNewHead->m_pPrev = nullptr;
                }
            }
            pCur->m_pPrev = nullptr;
            pCur->m_pNext = nullptr;
            pCur->ReleaseEffect();
        }
        pCur = pNext;
    }
}
