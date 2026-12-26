// src: RTTI (.?AVCParticleSystemQuery@@, .?AVIParticleSystemQuery@@ in client.dll)
// Reconstructed Source 2 CParticleSystemQuery methods (3 RVAs in client.dll, +793 B):
//   GetControlPointBoundsAndTransform (0x86dc40, 356 B),
//   TraceScene (0x86e490, 257 B),
//   GetEntityTransform (0x86ead0, 180 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_particlequery.h"

// client.dll:0x86dc40 (356 B)
void CParticleSystemQuery::GetControlPointBoundsAndTransform(
    IPsqParticleCollection* pParticles, int32_t nCP, CPsqVec3* pMins, CPsqVec3* pMaxs, CPsqTransform48* pOutTransform) {
    CPsqEntity* pEnt = nullptr;
    if (nCP >= 0 && pParticles->HasControlPointObject(nCP)) {
        uint64_t hRaw = pParticles->GetControlPointObject(nCP);
        if (hRaw) {
            uint32_t hEnt = static_cast<uint32_t>(hRaw);
            if (hEnt <= 0xFFFFFFFDu) {
                CPsqEntityIdentity* pIdent = g_pPsqEntityList->GetIdentity(hEnt & 0x7FFFu);
                if (pIdent && pIdent->m_nHandle == hEnt) {
                    pEnt = pIdent->m_pEntity;
                }
            }
        }
    }
    if (pEnt) {
        pEnt->GetRenderBounds(pMins, pMaxs);
        CPsqSceneNode* pNode = pEnt->m_pSceneNode;
        if (pNode->m_bDirty || PsqCheckSceneNodeDirty(&pNode->m_DirtyCheck, &g_PsqDirtyContext)) {
            pNode->UpdateWorldSpace();
        }
        *pOutTransform = pNode->m_Transform;
    } else {
        *pMins = *pMaxs = g_PsqVecZero;
        *pOutTransform = g_PsqIdentityTransform;
    }
}

// client.dll:0x86e490 (257 B)
int32_t CParticleSystemQuery::TraceScene(
    void* pA, CPsqHandleArg hHandle, void* pB,
    float f4, void* p5, float f6, float f7, float f8,
    CPsqPodVec3 v9,
    float f10, float f11, float f12, float f13, float f14, void* p15) {
    if (IPsqSceneSystem* pScene = g_pPsqSceneSystem) {
        return pScene->TraceScene(
            pA, hHandle, pB, f4, p5, f6, f7, f8, v9, f10, f11, f12, f13, f14, p15);
    }
    return 0;
}

// client.dll:0x86ead0 (180 B)
bool CParticleSystemQuery::GetEntityTransform(uint32_t hEntity, CPsqTransform48* pOut) {
    CPsqEntity* pEnt = PsqLookupEntityByHandle(hEntity);
    if (!pEnt) {
        return false;
    }
    CPsqSceneNode* pNode = pEnt->m_pSceneNode;
    if (pNode->m_bDirty || PsqCheckSceneNodeDirty(&pNode->m_DirtyCheck, &g_PsqDirtyContext)) {
        pNode->UpdateWorldSpace();
    }
    *pOut = pNode->m_Transform;
    return true;
}
