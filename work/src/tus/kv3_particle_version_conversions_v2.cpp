// src: host.dll:0x2976c0 (ConvertParticleBehaviorVersion9To10), 0x298000 (ConvertParticleStopAfterCPDuration),
//      0x298470 (ConvertParticleWorldTraceCollisionMode), 0x298820 (ConvertParticleBehaviorVersion1To2)
//      str "m_nBehaviorVersion", "C_OP_RenderSprites", "m_bFitCycleToLifetime", "m_nAnimationType",
//          "ANIMATION_TYPE_FIXED_RATE", "C_OP_StopAfterCPDuration", "m_flDuration", "PF_TYPE_CONTROL_POINT_COMPONENT",
//          "C_OP_WorldTraceConstraint", "m_nCollisionMode", "COLLISION_MODE_PER_PARTICLE_TRACE",
//          "C_OP_ContinuousEmitter", "m_flEmissionScale", "m_bScalePerParticle", "m_flScalePerParentParticle",
//          "C_INIT_CreateWithinSphere", "m_bUseHighestEndCP", "C_INIT_CreateFromCPs", "m_nIncrement",
//          "C_OP_NoiseEmitter" (3-DLL shared)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_particle_version_conversions_v2.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

#define FIND_NEXT_PARTICLE_OPERATOR(pRoot, pszArrayName, pszClassName, nIndex, pOut) \
    do { \
        KeyValues3* pOpArray = (pRoot)->FindMemberByName(pszArrayName); \
        (pOut) = nullptr; \
        if (pOpArray) { \
            int nOpCount = pOpArray->GetArrayElementCount(); \
            while ((nIndex) < nOpCount) { \
                KeyValues3* pOpElem = pOpArray->GetArrayElementChecked(nIndex); \
                ++(nIndex); \
                if (IsKV3ObjectOfClass(pOpElem, pszClassName)) { \
                    (pOut) = pOpElem; \
                    break; \
                } \
            } \
        } \
    } while (0)

int ConvertParticleBehaviorVersion9To10(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x2976c0 (675B x3)
    if (pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 0) != 9) {
        return 1;
    }
    int nCheckIdx = 0;
    KeyValues3* pFirst = nullptr;
    FIND_NEXT_PARTICLE_OPERATOR(pCtx->m_pRoot, "m_Renderers", "C_OP_RenderSprites", nCheckIdx, pFirst);
    if (pFirst) {
        int nIdx = 0;
        for (;;) {
            KeyValues3* pOp = nullptr;
            FIND_NEXT_PARTICLE_OPERATOR(pCtx->m_pRoot, "m_Renderers", "C_OP_RenderSprites", nIdx, pOp);
            if (!pOp) {
                break;
            }
            if (pOp->FindMemberStatic(0x08dc706du, "m_bFitCycleToLifetime") ||
                pOp->FindMemberStatic(0x6c1982d5u, "m_nAnimationType")) {
                bool bFit = pOp->GetMemberBool(CKV3MemberName(0x08dc706du, "m_bFitCycleToLifetime"), false);
                const char* pszAnimType = pOp->GetMemberStringRaw(
                    CKV3MemberName(0x6c1982d5u, "m_nAnimationType"), "ANIMATION_TYPE_FIXED_RATE");
                if (bFit || strcmp(pszAnimType, "ANIMATION_TYPE_FIXED_RATE") != 0) {
                    return 1;
                }
            }
        }
    }
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 10);
    return 1;
}

int ConvertParticleStopAfterCPDuration(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x298000 (1133B x3, 7-chunk)
    int nCheckIdx = 0;
    KeyValues3* pFirst = nullptr;
    FIND_NEXT_PARTICLE_OPERATOR(pCtx->m_pRoot, "m_PreEmissionOperators", "C_OP_StopAfterCPDuration", nCheckIdx, pFirst);
    if (pFirst) {
        int nIdx = 0;
        for (;;) {
            KeyValues3* pOp = nullptr;
            FIND_NEXT_PARTICLE_OPERATOR(pCtx->m_pRoot, "m_PreEmissionOperators", "C_OP_StopAfterCPDuration", nIdx, pOp);
            if (!pOp) {
                break;
            }
            if (pOp->FindMemberStatic(0x90474ca6u, "m_nCP") ||
                pOp->FindMemberStatic(0x6875ffeau, "m_nCPField")) {
                float flDuration = pOp->GetMemberFloat(CKV3MemberName(0x38d62ee3u, "m_flDuration"), 1.0f);
                int nCP = pOp->GetMemberInt(CKV3MemberName(0x90474ca6u, "m_nCP"), -1);
                int nCPField = pOp->GetMemberInt(CKV3MemberName(0x6875ffeau, "m_nCPField"), 0);
                pOp->RemoveMember(CKV3MemberName(0x38d62ee3u, "m_flDuration"));
                pOp->RemoveMember(CKV3MemberName(0x90474ca6u, "m_nCP"));
                pOp->RemoveMember(CKV3MemberName(0x6875ffeau, "m_nCPField"));
                KeyValues3* pDurKV = pOp->FindOrCreateMember(CKV3MemberName(0x38d62ee3u, "m_flDuration"), false);
                if (nCP > -1) {
                    pDurKV->SetToEmptyTable();
                    pDurKV->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_CONTROL_POINT_COMPONENT");
                    pDurKV->SetMemberInt(CKV3MemberName(0x5ea2ca0cu, "m_nControlPoint"), nCP);
                    pDurKV->SetMemberInt(CKV3MemberName(0x89f40ab6u, "m_nVectorComponent"), nCPField);
                    pDurKV->SetMemberString(CKV3MemberName(0x0b2dfb69u, "m_nMapType"), "PF_MAP_TYPE_MULT");
                    pDurKV->SetMemberFloat(CKV3MemberName(0x8cadb01au, "m_flMultFactor"), flDuration);
                } else {
                    pDurKV->SetToEmptyTable();
                    pDurKV->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_LITERAL");
                    pDurKV->SetMemberFloat(CKV3MemberName(0xa801bf0cu, "m_flLiteralValue"), flDuration);
                }
            }
        }
    }
    return 1;
}

int ConvertParticleWorldTraceCollisionMode(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x298470 (628B x3)
    int nCheckIdx = 0;
    KeyValues3* pFirst = nullptr;
    FIND_NEXT_PARTICLE_OPERATOR(pCtx->m_pRoot, "m_Constraints", "C_OP_WorldTraceConstraint", nCheckIdx, pFirst);
    if (pFirst) {
        int nIdx = 0;
        for (;;) {
            KeyValues3* pOp = nullptr;
            FIND_NEXT_PARTICLE_OPERATOR(pCtx->m_pRoot, "m_Constraints", "C_OP_WorldTraceConstraint", nIdx, pOp);
            if (!pOp) {
                break;
            }
            if (pOp->FindMemberStatic(0xf56a166au, "m_nCollisionMode")) {
                int nMode = pOp->GetMemberInt(CKV3MemberName(0xf56a166au, "m_nCollisionMode"), 0);
                pOp->RemoveMember(CKV3MemberName(0xf56a166au, "m_nCollisionMode"));
                KeyValues3* pModeKV = pOp->FindOrCreateMember(CKV3MemberName(0xf56a166au, "m_nCollisionMode"), false);
                switch (nMode) {
                case 0:
                default:
                    pModeKV->SetString("COLLISION_MODE_PER_PARTICLE_TRACE");
                    break;
                case 1:
                    pModeKV->SetString("COLLISION_MODE_PER_FRAME_PLANESET");
                    break;
                case 2:
                    pModeKV->SetString("COLLISION_MODE_INITIAL_TRACE_DOWN");
                    break;
                case 3:
                case 4:
                    pModeKV->SetString("COLLISION_MODE_USE_NEAREST_TRACE");
                    break;
                }
            }
        }
    }
    return 1;
}

int ConvertParticleBehaviorVersion1To2(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x298820 (1240B x3, 5-chunk)
    if (pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 0) != 1) {
        return 1;
    }
    bool bCanConvert = true;
    int nContIdx = 0;
    for (;;) {
        KeyValues3* pOp = nullptr;
        FIND_NEXT_PARTICLE_OPERATOR(pCtx->m_pRoot, "m_Emitters", "C_OP_ContinuousEmitter", nContIdx, pOp);
        if (!pOp) {
            break;
        }
        float flScale = pOp->GetMemberFloat(CKV3MemberName(0xb47d653du, "m_flEmissionScale"), 0.0f);
        if (flScale > 0.0f) {
            if (!pOp->GetMemberBool(CKV3MemberName(0x3e08a782u, "m_bScalePerParticle"), false)) {
                bCanConvert = false;
            } else {
                pOp->RemoveMember(CKV3MemberName(0x3e08a782u, "m_bScalePerParticle"));
                pOp->RemoveMember(CKV3MemberName(0xb47d653du, "m_flEmissionScale"));
                pOp->SetMemberFloat(CKV3MemberName(0xb09d7411u, "m_flScalePerParentParticle"), flScale);
            }
        } else if (pOp->FindMemberStatic(0xb47d653du, "m_flEmissionScale")) {
            pOp->RemoveMember(CKV3MemberName(0xb47d653du, "m_flEmissionScale"));
        }
    }
    if (!bCanConvert) {
        return 1;
    }
    int nSphereIdx = 0;
    for (;;) {
        KeyValues3* pOp = nullptr;
        FIND_NEXT_PARTICLE_OPERATOR(pCtx->m_pRoot, "m_Initializers", "C_INIT_CreateWithinSphere", nSphereIdx, pOp);
        if (!pOp) {
            break;
        }
        if (pOp->GetMemberBool(CKV3MemberName(0x408e6536u, "m_bUseHighestEndCP"), false)) {
            return 1;
        }
    }
    int nCPsIdx = 0;
    for (;;) {
        KeyValues3* pOp = nullptr;
        FIND_NEXT_PARTICLE_OPERATOR(pCtx->m_pRoot, "m_Initializers", "C_INIT_CreateFromCPs", nCPsIdx, pOp);
        if (!pOp) {
            break;
        }
        if (pOp->GetMemberInt(CKV3MemberName(0x3551b0c3u, "m_nIncrement"), 1) != 0) {
            return 1;
        }
    }
    int nNoiseIdx = 0;
    for (;;) {
        KeyValues3* pOp = nullptr;
        FIND_NEXT_PARTICLE_OPERATOR(pCtx->m_pRoot, "m_Emitters", "C_OP_NoiseEmitter", nNoiseIdx, pOp);
        if (!pOp) {
            break;
        }
        if (pOp->GetMemberFloat(CKV3MemberName(0xb47d653du, "m_flEmissionScale"), 0.0f) > 0.0f) {
            return 1;
        }
    }
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 2);
    return 1;
}
