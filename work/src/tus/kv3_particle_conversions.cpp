// src: host.dll:0x295830 (ConvertParticleBehaviorVersion6To8), 0x295f00 (ConvertParticleRenderModelsLooping)
//      str "m_nBehaviorVersion", "m_Initializers", "m_Operators", "m_Renderers", "C_OP_RenderModels", "m_bForceLoopingAnimation"
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_particle_conversions.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

static KeyValues3* FindNextOperatorOfClass(KeyValues3* pRoot, const char* pszArrayName, const char* pszClassName, int& nIndex) {
    KeyValues3* pArray = pRoot->FindMemberByName(pszArrayName);
    KeyValues3* pFound = nullptr;
    if (pArray) {
        int nCount = pArray->GetArrayElementCount();
        while (nIndex < nCount) {
            KeyValues3* pElem = pArray->GetArrayElementChecked(nIndex);
            ++nIndex;
            if (IsKV3ObjectOfClass(pElem, pszClassName)) {
                pFound = pElem;
                break;
            }
        }
    }
    return pFound;
}

int ConvertParticleBehaviorVersion6To8(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x295830 (692B x3)
    if (pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 0) == 6) {
        int nIndex = 0;
        if (FindNextOperatorOfClass(pCtx->m_pRoot, "m_Initializers", "C_INIT_RemapInitialCPDirectionToRotation", nIndex)) {
            return 1;
        }
        pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 7);
    }
    if (pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 0) == 7) {
        int nIndex = 0;
        if (FindNextOperatorOfClass(pCtx->m_pRoot, "m_Initializers", "C_INIT_CreateSequentialPath", nIndex)) {
            return 1;
        }
        int nOpIdx = 0;
        if (FindNextOperatorOfClass(pCtx->m_pRoot, "m_Operators", "C_OP_LockToSavedSequentialPath", nOpIdx)) {
            return 1;
        }
        pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 8);
    }
    return 1;
}

int ConvertParticleRenderModelsLooping(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x295f00 (258B x3)
    int nIndex = 0;
    while (KeyValues3* pOp = FindNextOperatorOfClass(pCtx->m_pRoot, "m_Renderers", "C_OP_RenderModels", nIndex)) {
        pOp->SetMemberBool(CKV3MemberName(0xc2d7880eu, "m_bForceLoopingAnimation"), true);
    }
    return 1;
}
