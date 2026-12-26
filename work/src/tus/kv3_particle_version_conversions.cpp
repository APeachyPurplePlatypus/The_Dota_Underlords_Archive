// src: host.dll:0x2968d0 (ConvertParticleBehaviorVersion8To9), 0x296aa0 (ConvertParticleFitCycleToLifetime),
//      0x296c20 (ConvertParticlePreEmissionOperators), 0x296dc0 (ConvertParticleSetMethod),
//      0x297970 (ConvertParticleRenderColorScale), 0x2986f0 (ConvertParticleBehaviorVersion0To1),
//      0x298d00 (ConvertParticleBehaviorVersion2To3), 0x298ea0 (ConvertParticleBehaviorVersion3To4),
//      0x298fd0 (ConvertParticleBehaviorVersion4To5), 0x299210 (ConvertParticleFirstMultipleOverride),
//      0x299340 (ConvertParticleBehaviorVersion5To6), 0x299470 (ConvertParticleInitFromKilledParentParticles)
//      str "m_nBehaviorVersion", "m_bFitCycleToLifetime", "m_PreEmissionOperators", "m_nSetMethod",
//          "m_vecColorScale", "m_vecTailColorScale", "m_nFirstMultipleOverride_BackwardCompat",
//          "m_bInitFromKilledParentParticles" (3-DLL shared KV3 particle version conversions)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_particle_version_conversions.cpp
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

static inline void SetParticleFloatLiteralInline(KeyValues3* pKV, float flVal) {
    pKV->SetToEmptyTable();
    pKV->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PF_TYPE_LITERAL");
    pKV->SetMemberFloat(CKV3MemberName(0xa801bf0cu, "m_flLiteralValue"), flVal);
}

static inline void SetParticleVecLiteralColor(KeyValues3* pKV, Color col) {
    pKV->SetToEmptyTable();
    pKV->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PVEC_TYPE_LITERAL_COLOR");
    pKV->SetMemberColor(CKV3MemberName(0x77321c45u, "m_LiteralColor"), col);
}

static inline void SetParticleVecLiteral(KeyValues3* pKV, Vector v) {
    pKV->SetToEmptyTable();
    pKV->SetMemberString(CKV3MemberName(0x79b4fb03u, "m_nType"), "PVEC_TYPE_LITERAL");
    pKV->SetMemberFloatArray(CKV3MemberName(0x8b2ec0e1u, "m_vLiteralValue"), 3, &v.x);
}

int ConvertParticleBehaviorVersion8To9(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x2968d0 (458B x3)
    if (pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 0) != 8) {
        return 1;
    }
    int nInitIdx = 0;
    if (FindNextOperatorOfClass(pCtx->m_pRoot, "m_Initializers", "C_INIT_InheritFromParentParticles", nInitIdx)) {
        return 1;
    }
    int nOpIdx = 0;
    if (FindNextOperatorOfClass(pCtx->m_pRoot, "m_Operators", "C_OP_InheritFromParentParticles", nOpIdx)) {
        return 1;
    }
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 9);
    return 1;
}

int ConvertParticleFitCycleToLifetime(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x296aa0 (381B x3, 3-chunk)
    uint32_t nRenderersHash = MakeKV3StringToken("m_Renderers");
    KeyValues3* pRenderers = pCtx->m_pRoot->FindMemberStatic(nRenderersHash, "m_Renderers");
    if (pRenderers) {
        for (int i = pRenderers->GetArrayElementCount() - 1; i >= 0; --i) {
            KeyValues3* pElem = pRenderers->GetArrayElementChecked(i);
            if (pElem->FindMemberStatic(0x08dc706du, "m_bFitCycleToLifetime")) {
                bool bFit = pElem->GetMemberBool(CKV3MemberName(0x08dc706du, "m_bFitCycleToLifetime"), false);
                pElem->RemoveMember(CKV3MemberName(0x08dc706du, "m_bFitCycleToLifetime"));
                pElem->SetMemberString(
                    CKV3MemberName(0x6c1982d5u, "m_nAnimationType"),
                    bFit ? "ANIMATION_TYPE_FIT_LIFETIME" : "ANIMATION_TYPE_FIXED_RATE");
            }
        }
    }
    return 1;
}

static const char* s_PreEmissionOpClasses[26] = {
    "C_OP_RemapSpeedtoCP",
    "C_OP_RemapModelVolumetoCP",
    "C_OP_RemapBoundingVolumetoCP",
    "C_OP_RemapAverageScalarValuetoCP",
    "C_OP_RampCPLinearRandom",
    "C_OP_SetParentControlPointsToChildCP",
    "C_OP_SetControlPointPositions",
    "C_OP_SetSingleControlPointPosition",
    "C_OP_SetRandomControlPointPosition",
    "C_OP_SetControlPointOrientation",
    "C_OP_SetControlPointFromObjectScale",
    "C_OP_DistanceBetweenCPsToCP",
    "C_OP_SetControlPointToPlayer",
    "C_OP_SetControlPointToHand",
    "C_OP_SetControlPointToHMD",
    "C_OP_SetControlPointPositionToTimeOfDayValue",
    "C_OP_SetControlPointToCenter",
    "C_OP_StopAfterCPDuration",
    "C_OP_SetControlPointRotation",
    "C_OP_RemapCPtoCP",
    "C_OP_HSVShiftToCP",
    "C_OP_SetControlPointToImpactPoint",
    "C_OP_SetCPOrientationToPointAtCP",
    "C_OP_EnableChildrenFromParentParticleCount",
    "C_OP_DriveCPFromGlobalSoundFloat",
    "C_OP_SetControlPointFieldToWater",
};

int ConvertParticlePreEmissionOperators(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x296c20 (411B x3, 3-chunk)
    KeyValues3* pRoot = pCtx->m_pRoot;
    KeyValues3* pPreEmit = pRoot->FindMemberByName("m_PreEmissionOperators");
    if (!pPreEmit) {
        pPreEmit = pRoot->FindOrCreateMemberChecked(
            CKV3MemberNameChecked("m_PreEmissionOperators"), false);
        pPreEmit->MakeArray();
    }
    KeyValues3* pOps = pCtx->m_pRoot->FindMemberStatic(0xdc3b3e21u, "m_Operators");
    if (pOps) {
        for (int i = pOps->GetArrayElementCount() - 1; i >= 0; --i) {
            KeyValues3* pOp = pOps->GetArrayElementChecked(i);
            for (unsigned int k = 0; k < 26; ++k) {
                if (IsKV3ObjectOfClass(pOp, s_PreEmissionOpClasses[k])) {
                    KeyValues3* pDst = pPreEmit->ArrayInsertBefore(0);
                    pDst->CopyFrom(pOp);
                    pOps->ArrayRemoveElements(i, 1);
                    break;
                }
            }
        }
    }
    return 1;
}

int ConvertParticleSetMethod(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x296dc0 (1064B x3, 5-chunk)
    uint32_t nOpsHash = MakeKV3StringToken("m_Operators");
    KeyValues3* pOps = pCtx->m_pRoot->FindMemberStatic(nOpsHash, "m_Operators");
    if (pOps) {
        int nCount = pOps->GetArrayElementCount();
        for (int i = nCount - 1; i >= 0; --i) {
            KeyValues3* pOp = pOps->GetArrayElementChecked(i);
            if (pOp->FindMemberStatic(0x3a42264eu, "m_bScaleInitialValue")) {
                bool bVal = pOp->GetMemberBool(CKV3MemberName(0x3a42264eu, "m_bScaleInitialValue"), false);
                pOp->RemoveMember(CKV3MemberName(0x3a42264eu, "m_bScaleInitialValue"));
                pOp->SetMemberString(
                    CKV3MemberName(0x7a597513u, "m_nSetMethod"),
                    bVal ? "PARTICLE_SET_SCALE_INITIAL_VALUE" : "PARTICLE_SET_REPLACE_VALUE");
            }
        }
        for (int i = nCount - 1; i >= 0; --i) {
            KeyValues3* pOp = pOps->GetArrayElementChecked(i);
            if (pOp->FindMemberStatic(0x6b8071e5u, "m_bScaleInitialRange") ||
                pOp->FindMemberStatic(0x1d5a3fa6u, "m_bScaleCurrent")) {
                bool bInitRange = pOp->GetMemberBool(CKV3MemberName(0x6b8071e5u, "m_bScaleInitialRange"), false);
                pOp->RemoveMember(CKV3MemberName(0x3a42264eu, "m_bScaleInitialValue"));
                if (!bInitRange) {
                    if (pOp->FindMemberStatic(0x1d5a3fa6u, "m_bScaleCurrent")) {
                        bool bCur = pOp->GetMemberBool(CKV3MemberName(0x1d5a3fa6u, "m_bScaleCurrent"), false);
                        pOp->RemoveMember(CKV3MemberName(0x1d5a3fa6u, "m_bScaleCurrent"));
                        pOp->SetMemberString(
                            CKV3MemberName(0x7a597513u, "m_nSetMethod"),
                            bCur ? "PARTICLE_SET_SCALE_CURRENT_VALUE" : "PARTICLE_SET_REPLACE_VALUE");
                    }
                } else {
                    pOp->SetMemberString(CKV3MemberName(0x7a597513u, "m_nSetMethod"), "PARTICLE_SET_SCALE_INITIAL_VALUE");
                }
            }
        }
    }
    uint32_t nInitHash = MakeKV3StringToken("m_Initializers");
    KeyValues3* pInits = pCtx->m_pRoot->FindMemberStatic(nInitHash, "m_Initializers");
    if (pInits) {
        for (int i = pInits->GetArrayElementCount() - 1; i >= 0; --i) {
            KeyValues3* pInit = pInits->GetArrayElementChecked(i);
            if (pInit->FindMemberStatic(0x6b8071e5u, "m_bScaleInitialRange")) {
                bool bVal = pInit->GetMemberBool(CKV3MemberName(0x6b8071e5u, "m_bScaleInitialRange"), false);
                pInit->RemoveMember(CKV3MemberName(0x3a42264eu, "m_bScaleInitialValue"));
                pInit->SetMemberString(
                    CKV3MemberName(0x7a597513u, "m_nSetMethod"),
                    bVal ? "PARTICLE_SET_SCALE_INITIAL_VALUE" : "PARTICLE_SET_REPLACE_VALUE");
            }
        }
    }
    return 1;
}

int ConvertParticleRenderColorScale(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x297970 (1666B x3, 6-chunk)
    uint32_t nRenderersHash = MakeKV3StringToken("m_Renderers");
    KeyValues3* pRenderers = pCtx->m_pRoot->FindMemberStatic(nRenderersHash, "m_Renderers");
    if (!pRenderers) {
        return 1;
    }
    int nCount = pRenderers->GetArrayElementCount();
    for (int i = nCount - 1; i >= 0; --i) {
        KeyValues3* pElem = pRenderers->GetArrayElementChecked(i);
        if (pElem->FindMemberStatic(0x8d4334efu, "m_ColorScale")) {
            Color col = pElem->GetMemberColor(
                CKV3MemberName(0x8d4334efu, "m_ColorScale"), Color(255, 255, 255, 255));
            pElem->RemoveMember(CKV3MemberName(0x8d4334efu, "m_ColorScale"));
            SetParticleVecLiteralColor(
                pElem->FindOrCreateMember(CKV3MemberName(0xfa7ad475u, "m_vecColorScale"), false),
                Color(col.r, col.g, col.b, 255));
        }
    }
    for (int i = nCount - 1; i >= 0; --i) {
        KeyValues3* pElem = pRenderers->GetArrayElementChecked(i);
        if (pElem->FindMemberStatic(0x04ca5301u, "m_Color")) {
            Color col = pElem->GetMemberColor(
                CKV3MemberName(0x04ca5301u, "m_Color"), Color(255, 255, 255, 255));
            pElem->RemoveMember(CKV3MemberName(0x04ca5301u, "m_Color"));
            SetParticleVecLiteralColor(
                pElem->FindOrCreateMember(CKV3MemberName(0xfa7ad475u, "m_vecColorScale"), false),
                Color(col.r, col.g, col.b, 255));
        }
    }
    for (int i = nCount - 1; i >= 0; --i) {
        KeyValues3* pElem = pRenderers->GetArrayElementChecked(i);
        if (pElem->FindMemberStatic(0xf0384b48u, "m_vEndTrailTintFactor")) {
            Vector4D vTint4 = pElem->GetMemberVector4D(
                CKV3MemberName(0xf0384b48u, "m_vEndTrailTintFactor"), Vector4D(1.0f, 1.0f, 1.0f, 1.0f));
            pElem->RemoveMember(CKV3MemberName(0xf0384b48u, "m_vEndTrailTintFactor"));
            Vector vTint = { vTint4.x, vTint4.y, vTint4.z };
            Vector vOne = { 1.0f, 1.0f, 1.0f };
            if (vTint == vOne) {
                SetParticleVecLiteralColor(
                    pElem->FindOrCreateMember(CKV3MemberName(0xe50b5efcu, "m_vecTailColorScale"), false),
                    Color(255, 255, 255, 255));
            } else {
                SetParticleVecLiteral(
                    pElem->FindOrCreateMember(CKV3MemberName(0xe50b5efcu, "m_vecTailColorScale"), false),
                    vTint);
            }
            SetParticleFloatLiteralInline(
                pElem->FindOrCreateMember(CKV3MemberName(0x6c9f823du, "m_flTailAlphaScale"), false),
                vTint4.w);
        }
    }
    return 1;
}

int ConvertParticleBehaviorVersion0To1(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x2986f0 (290B x3)
    if (pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 0) != 0) {
        return 1;
    }
    int nIdx = 0;
    if (FindNextOperatorOfClass(pCtx->m_pRoot, "m_PreEmissionOperators", "C_OP_SetControlPointRotation", nIdx)) {
        return 1;
    }
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 1);
    return 1;
}

int ConvertParticleBehaviorVersion2To3(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x298d00 (406B x3)
    if (pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 0) != 2) {
        return 1;
    }
    int nIdx = 0;
    while (KeyValues3* pOp = FindNextOperatorOfClass(pCtx->m_pRoot, "m_ForceGenerators", "C_OP_TwistAroundAxis", nIdx)) {
        bool bLocal = pOp->GetMemberBool(CKV3MemberName(0x1de69161u, "m_bLocalSpace"), false);
        int nCP = pOp->GetMemberInt(CKV3MemberName(0x19afb1c1u, "m_nControlPointNumber"), 0);
        if (bLocal && nCP != 0) {
            return 1;
        }
    }
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 3);
    return 1;
}

int ConvertParticleBehaviorVersion3To4(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x298ea0 (300B x3)
    if (pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 0) != 3) {
        return 1;
    }
    int nIdx = 0;
    if (FindNextOperatorOfClass(pCtx->m_pRoot, "m_Initializers", "C_INIT_RemapInitialCPDirectionToRotation", nIdx)) {
        return 1;
    }
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 4);
    return 1;
}

int ConvertParticleBehaviorVersion4To5(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x298fd0 (561B x3)
    if (pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 0) != 4) {
        return 1;
    }
    for (int i = 0; i < pCtx->m_pRoot->GetMemberCount(); ++i) {
        KeyValues3* pMem = pCtx->m_pRoot->GetMemberByIndex(i);
        if (pMem && pMem->GetType() == 8) {
            for (int j = pMem->GetArrayElementCount() - 1; j >= 0; --j) {
                KeyValues3* pElem = pMem->GetArrayElementChecked(j);
                if (pElem->GetMemberBoolChecked(CKV3MemberNameChecked("m_bDisableOperator"), false) == true) {
                    return 1;
                }
            }
        }
    }
    uint32_t nChildHash = MakeKV3StringToken("m_Children");
    KeyValues3* pChildren = pCtx->m_pRoot->FindMemberStatic(nChildHash, "m_Children");
    if (pChildren && pChildren->GetType() == 8) {
        for (int j = pChildren->GetArrayElementCount() - 1; j >= 0; --j) {
            KeyValues3* pElem = pChildren->GetArrayElementChecked(j);
            if (pElem->GetMemberBoolChecked(CKV3MemberNameChecked("m_bDisableChild"), false) == true) {
                return 1;
            }
        }
    }
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 5);
    return 1;
}

int ConvertParticleFirstMultipleOverride(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x299210 (295B x3, 3-chunk)
    bool bMoved = false;
    uint32_t nInitHash = MakeKV3StringToken("m_Initializers");
    KeyValues3* pInits = pCtx->m_pRoot->FindMemberStatic(nInitHash, "m_Initializers");
    if (pInits) {
        int nCount = pInits->GetArrayElementCount();
        int nInsertPos = nCount;
        for (int i = nCount - 1; i >= 0; --i) {
            KeyValues3* pElem = pInits->GetArrayElementChecked(i);
            if (MatchesParticleNodeRule(pElem)) {
                --nInsertPos;
                bMoved = true;
                if (i != nInsertPos) {
                    KeyValues3* pDst = pInits->ArrayInsertAfter(nInsertPos);
                    pDst->CopyFrom(pElem);
                    pInits->ArrayRemoveElements(i, 1);
                }
            }
        }
        if (bMoved) {
            pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x9926a331u, "m_nFirstMultipleOverride_BackwardCompat"), nInsertPos);
        }
    }
    return 1;
}

int ConvertParticleBehaviorVersion5To6(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x299340 (296B x3)
    if (pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 0) != 5) {
        return 1;
    }
    uint32_t nInitHash = MakeKV3StringToken("m_Initializers");
    KeyValues3* pInitializers = pCtx->m_pRoot->FindMemberStatic(nInitHash, "m_Initializers");
    if (pInitializers) {
        for (int i = pInitializers->GetArrayElementCount() - 1; i >= 0; --i) {
            if (!MatchesParticleNodeRule(pInitializers->GetArrayElementChecked(i))) {
                return 1;
            }
        }
    }
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x579eb314u, "m_nBehaviorVersion"), 6);
    pCtx->m_pRoot->RemoveMember(CKV3MemberName(0x9926a331u, "m_nFirstMultipleOverride_BackwardCompat"));
    return 1;
}

struct KilledParentEmitterRule_t {
    const char* m_pszClassName;
    const char* m_pszMemberName;
    bool m_bIsBool;
};

// src: host.dll:.data+0xf00 (0x396f00)
static KilledParentEmitterRule_t s_KilledParentEmitterRules[2] = {
    { "C_OP_ContinuousEmitter", "m_bInitFromKilledParentParticles", false },
    { "C_OP_InstantaneousEmitter", "m_flInitFromKilledParentParticles", true },
};

int ConvertParticleInitFromKilledParentParticles(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x299470 (863B x3, 7-chunk)
    uint32_t nEmitHash = MakeKV3StringToken("m_Emitters");
    KeyValues3* pEmitters = pCtx->m_pRoot->FindMemberStatic(nEmitHash, "m_Emitters");
    if (pEmitters) {
        for (int i = pEmitters->GetArrayElementCount() - 1; i >= 0; --i) {
            KeyValues3* pEmit = pEmitters->GetArrayElementChecked(i);
            const char* pszClass = pEmit->GetMemberStringRaw(CKV3MemberName(0x2b234708u, "_class"), "");
            for (unsigned int k = 0; k < 2; ++k) {
                if (strcmp(pszClass, s_KilledParentEmitterRules[k].m_pszClassName) == 0) {
                    if (s_KilledParentEmitterRules[k].m_bIsBool) {
                        if (!pEmit->GetMemberBoolChecked(CKV3MemberNameChecked(s_KilledParentEmitterRules[k].m_pszMemberName), false)) {
                            continue;
                        }
                    } else {
                        if (!(pEmit->GetMemberFloatChecked(
                                CKV3MemberNameChecked(s_KilledParentEmitterRules[k].m_pszMemberName), 0.0f) > 0.0f)) {
                            continue;
                        }
                    }
                    uint32_t nInitHash = MakeKV3StringToken("m_Initializers");
                    KeyValues3* pInits = pCtx->m_pRoot->FindMemberStatic(nInitHash, "m_Initializers");
                    if (pInits) {
                        for (int j = pInits->GetArrayElementCount() - 1; j >= 0; --j) {
                            KeyValues3* pInit = pInits->GetArrayElementChecked(j);
                            const char* pszInitClass = pInit->GetMemberStringRaw(CKV3MemberName(0x2b234708u, "_class"), "");
                            if (strcmp(pszInitClass, "C_INIT_InitFromParentKilled") == 0 ||
                                pInit->GetMemberBool(CKV3MemberName(0x52468299u, "m_bRunForParentApplyKillList"), true)) {
                                if (pInit->GetMemberBool(CKV3MemberName(0xad1565c2u, "m_bDisableOperator"), false)) {
                                    pInit->SetMemberBool(CKV3MemberName(0xad1565c2u, "m_bDisableOperator"), false);
                                }
                            }
                        }
                    }
                    return 1;
                }
            }
        }
    }
    return 1;
}
