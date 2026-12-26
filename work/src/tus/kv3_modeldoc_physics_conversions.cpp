// src: host.dll:0x28d710, 0x28e180, 0x290d20, 0x291af0, 0x291d70, 0x294170
//      str "PhysicsFile", "PhysicsMeshFile", "PhysicsHullFile", "BreakPieceExternal", "BreakPieceEmbedded",
//          "GenericGameData", "prop_data", "PhysicsShapeCapsule", "placement_mode", "recenter_on_parent_bone"
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_modeldoc_physics_conversions.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

int ConvertPhysicsFileToMeshOrHull(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x28d710 (609B x3, 5-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        KeyValues3* pCur = it.Current();
        if (IsKV3ObjectOfClass(pCur, "PhysicsFile")) {
            CUtlStringKV3 sShapeType;
            pCur->GetMemberString(CKV3MemberName(0x0b9e0bb2u, "shapeType"), &sShapeType, "");
            if (V_stristr_fast(sShapeType.Get(), "mesh")) {
                SetKV3ObjectClass(pCur, "PhysicsMeshFile");
                pCur->RemoveMember(CKV3MemberName(0xa1cffd73u, "faceMergeAngle"));
            } else {
                SetKV3ObjectClass(pCur, "PhysicsHullFile");
                int nMaxVerts = pCur->GetMemberInt(CKV3MemberName(0x21f3938du, "maxVerticesPerHull"), 0);
                pCur->SetMemberInt(CKV3MemberName(0x595adfa2u, "maxHullVertices"), nMaxVerts);
            }
            pCur->RemoveMember(CKV3MemberName(0x0b9e0bb2u, "shapeType"));
            pCur->RemoveMember(CKV3MemberName(0x21f3938du, "maxVerticesPerHull"));
        }
        it.Advance();
    }
    return 1;
}

int ConvertBreakPieceProperties(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x28e180 (1026B x3, 3-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        KeyValues3* pCur = it.Current();
        if (IsKV3ObjectOfClass(pCur, "BreakPieceExternal") || IsKV3ObjectOfClass(pCur, "BreakPieceEmbedded")) {
            if (pCur->GetMemberBool(CKV3MemberName(0xaaa8ce5au, "is_debris"), false) == true) {
                pCur->SetMemberString(CKV3MemberName(0x3a17015au, "collision_group"), "debris");
            }
            int nHealth = pCur->GetMemberInt(CKV3MemberName(0x9aa70a58u, "health"), -1);
            if (nHealth > 0) {
                KeyValues3* pCmd = pCur->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false)->ArrayAddToTail();
                SetKV3ObjectClass(pCmd, "BreakCommand");
                pCmd->SetMemberString(CKV3MemberName(0x7c2698d5u, "game_class"), "health_override");
                pCmd->FindOrCreateMember(CKV3MemberName(0xbfad98c0u, "game_keys"), false)
                    ->SetMemberInt(CKV3MemberName(0x9aa70a58u, "health"), nHealth);
            }
            float flBurstScale = pCur->GetMemberFloat(CKV3MemberName(0x57b235bfu, "burst_scale"), 0.0f);
            float flBurstRand = pCur->GetMemberFloat(CKV3MemberName(0xa0e26ffau, "burst_randomize"), 0.0f);
            if (flBurstScale > 0.0f || flBurstRand > 0.0f) {
                KeyValues3* pCmd = pCur->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false)->ArrayAddToTail();
                SetKV3ObjectClass(pCmd, "BreakCommand");
                pCmd->SetMemberString(CKV3MemberName(0x7c2698d5u, "game_class"), "uniform_burst");
                pCmd->FindOrCreateMember(CKV3MemberName(0xbfad98c0u, "game_keys"), false)
                    ->SetMemberFloat(CKV3MemberName(0x57b235bfu, "burst_scale"), flBurstScale);
                pCmd->FindOrCreateMember(CKV3MemberName(0xbfad98c0u, "game_keys"), false)
                    ->SetMemberFloat(CKV3MemberName(0xa0e26ffau, "burst_randomize"), flBurstRand);
            }
        }
        it.Advance();
    }
    return 1;
}

int ConvertPropDataRemoveBreakableKeys(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x290d20 (527B x3, 3-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        KeyValues3* pCur = it.Current();
        if (IsKV3ObjectOfClass(pCur, "GenericGameData")) {
            const char* pszGameClass = pCur->GetMemberStringRaw(CKV3MemberName(0x7c2698d5u, "game_class"), "");
            if (strcmp(pszGameClass, "prop_data") == 0) {
                if (KeyValues3* pKeys = pCur->FindMemberStatic(0xbfad98c0u, "game_keys")) {
                    pKeys->RemoveMember(CKV3MemberName(0x4b650fbdu, "breakable_model"));
                    pKeys->RemoveMember(CKV3MemberName(0x98af1824u, "breakable_skin"));
                    pKeys->RemoveMember(CKV3MemberName(0xb1bdb048u, "breakable_count"));
                }
            }
        }
        it.Advance();
    }
    return 1;
}

int ConvertPhysicsShapesDefaultProps(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x291af0 (626B x3, 3-chunk)
    const char* classes[] = {
        "PhysicsFileReference",
        "BasePhysicsShape",
        "PhysicsShapeCapsule",
        "PhysicsShapeHull",
        "PhysicsShapeMesh",
        "PhysicsShapeSphere",
    };
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        if (IsKV3ClassInList(it.Current(), classes, 6)) {
            if (KeyValues3* pSurf = it.Current()->FindMemberStatic(0x5345f5c9u, "surface_prop")) {
                if (pSurf->IsStringEqual("")) {
                    pSurf->SetString("default");
                }
            }
            if (KeyValues3* pColl = it.Current()->FindMemberStatic(0x66caecdd, "collision_prop")) {
                if (pColl->IsStringEqual("")) {
                    pColl->SetString("default");
                }
            }
        }
        it.Advance();
    }
    return 1;
}

int ConvertBreakPiecePlacementMode(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x291d70 (499B x3, 3-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        KeyValues3* pCur = it.Current();
        if (IsKV3ObjectOfClass(pCur, "BreakPieceExternal") || IsKV3ObjectOfClass(pCur, "BreakPieceEmbedded")) {
            const char* pszBone = pCur->GetMemberStringRaw(CKV3MemberName(0xa28d8038u, "placement_bone"), "");
            const char* pszAttach = pCur->GetMemberStringRaw(CKV3MemberName(0x5d1967a0u, "placement_attach"), "");
            if (pszBone && pszBone[0]) {
                pCur->SetMemberString(CKV3MemberName(0xb4bc2f54u, "placement_mode"), "bone");
            } else if (pszAttach && pszAttach[0]) {
                pCur->SetMemberString(CKV3MemberName(0xb4bc2f54u, "placement_mode"), "attachment");
            }
        }
        it.Advance();
    }
    return 1;
}

int ConvertPhysicsFileRecenterOnParentBone(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x294170 (290B x3, 3-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        if (IsKV3ObjectOfClass(it.Current(), "PhysicsFile")) {
            it.Current()->SetMemberBool(CKV3MemberName(0x85e9b6e1u, "recenter_on_parent_bone"), true);
        }
        it.Advance();
    }
    return 1;
}
