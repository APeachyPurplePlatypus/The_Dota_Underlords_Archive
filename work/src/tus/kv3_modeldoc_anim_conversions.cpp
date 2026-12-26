// src: host.dll:0x28cd80, 0x2909b0, 0x291f70, 0x292080, 0x2923c0, 0x292ca0, 0x292ef0, 0x293170, 0x2936e0, 0x293880
//      str "EditorDynamicConfig", "BodyGroup", "BodyGroupChoice", "IKChain", "IKChainOld", "IKData", "WeightList",
//          "AE_NPC_START_POWERED_RAGDOLL", "AnimFile", "SequenceMarkup", "BlendList", "AnimationList", "anim_name"
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_modeldoc_anim_conversions.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

void ConvertEditorDynamicConfig(KeyValues3* pSrc, KeyValues3* pDst) { // src: host.dll:0x28cd80 (950B x3, 3-chunk)
    SetKV3ObjectClass(pDst, "EditorDynamicConfig");
    pDst->SetMemberString(
        CKV3MemberName(0x70e8f456u, "name"),
        pSrc->GetMemberStringRaw(CKV3MemberName(0x70e8f456u, "name"), ""));
    KeyValues3* pSrcChildren = pSrc->FindMemberStatic(0x55ec7c72u, "children");
    if (!pSrcChildren) {
        return;
    }
    KeyValues3* pDstChildren = pDst->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false);
    KeyValues3::ArrayIter it = pSrcChildren->GetArrayIter();
    KeyValues3* pChild = nullptr;
    while (it.GetCurrent(pChild)) {
        KeyValues3* pDstChild = pDstChildren->ArrayAddToTail();
        bool bBoneMerge = IsKV3ObjectOfClass(pChild, "PreviewBoneMergedModel");
        bool bBoneAttach = IsKV3ObjectOfClass(pChild, "PreviewBoneAttachedModel");
        bool bAttach = IsKV3ObjectOfClass(pChild, "PreviewAttachmentModel");
        if (!bBoneMerge && !bBoneAttach && !bAttach) {
            pDstChild->CopyFrom(pChild);
        } else {
            SetKV3ObjectClass(pDstChild, "ConfigAttachedModel");
            pDstChild->SetMemberString(
                CKV3MemberName(0x70e8f456u, "name"),
                pChild->GetMemberStringRaw(CKV3MemberName(0x70e8f456u, "name"), ""));
            pDstChild->SetMemberString(
                CKV3MemberName(0xa8def3adu, "model_name"),
                pChild->GetMemberStringRaw(CKV3MemberName(0xa8def3adu, "model_name"), ""));
            if (bBoneMerge) {
                pDstChild->SetMemberString(CKV3MemberName(0x69177f0eu, "attachment_type"), "bonemerge");
            } else {
                pDstChild->SetMemberString(CKV3MemberName(0x69177f0eu, "attachment_type"), "attach");
                pDstChild->SetMemberString(
                    CKV3MemberName(0x1cf82d06u, "attach_point"),
                    pChild->GetMemberStringRaw(CKV3MemberName(0x1cf82d06u, "attach_point"), ""));
                pDstChild->SetMemberBool(
                    CKV3MemberName(0x5f865cd9u, "use_additional_offset"),
                    pChild->GetMemberBool(CKV3MemberName(0x5f865cd9u, "use_additional_offset"), false));
                pDstChild->SetMemberVectorStatic(
                    0xb53835efu, "relative_origin",
                    pChild->GetMemberVector(CKV3MemberName(0xb53835efu, "relative_origin"), vec3_origin));
                pDstChild->SetMemberQAngleStatic(
                    0xa03507b9u, "relative_angles",
                    pChild->GetMemberQAngle(CKV3MemberName(0xa03507b9u, "relative_angles"), vec3_angle));
            }
        }
        it.Advance();
    }
}

int ConvertBodyGroupMeshesToChoices(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x2909b0 (649B x3, 5-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        KeyValues3* pCur = it.Current();
        if (IsKV3ObjectOfClass(pCur, "BodyGroup")) {
            if (KeyValues3* pMeshes = pCur->FindMemberStatic(0x629fcccfu, "meshes")) {
                for (int i = 0; i < pMeshes->GetArrayElementCount(); ++i) {
                    KeyValues3* pChoice = pCur->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false)->ArrayAddToTail();
                    SetKV3ObjectClass(pChoice, "BodyGroupChoice");
                    KeyValues3* pChoiceMeshes = pChoice->FindOrCreateMember(CKV3MemberName(0x629fcccfu, "meshes"), false);
                    CUtlStringKV3 sMesh(pMeshes->GetArrayElementChecked(i)->GetStringWithDefault(""));
                    if (!sMesh.IsEmpty()) {
                        pChoiceMeshes->ArrayAddToTail()->SetString(sMesh.Get());
                    }
                }
                pCur->RemoveMember(pMeshes);
            }
        }
        it.Advance();
    }
    return 1;
}

int ConvertIKChainToIKChainOld(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x291f70 (267B x3, 3-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        KeyValues3* pCur = it.Current();
        if (IsKV3ObjectOfClass(pCur, "IKChain")) {
            SetKV3ObjectClass(pCur, "IKChainOld");
        }
        it.Advance();
    }
    return 1;
}

int ConvertIKRigsToIKData(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x292080 (825B x3, 5-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        KeyValues3* pCur = it.Current();
        if (IsKV3ObjectOfClass(pCur, "IKRigSimple") ||
            IsKV3ObjectOfClass(pCur, "IKRigBiped") ||
            IsKV3ObjectOfClass(pCur, "IKRigBug") ||
            IsKV3ObjectOfClass(pCur, "BaseIKRig")) {
            if (KeyValues3* pRootNode = pCtx->m_pRoot->FindMemberStatic(0x44c28df7u, "rootNode")) {
                if (KeyValues3* pRootChildren = pRootNode->FindMemberStatic(0x55ec7c72u, "children")) {
                    for (int i = 0; i < pRootChildren->GetArrayElementCount(); ++i) {
                        if (pRootChildren->GetArrayElementChecked(i) == pCur) {
                            KeyValues3* pRootNode2 = pCtx->m_pRoot->FindMemberStatic(0x44c28df7u, "rootNode");
                            KeyValues3* pChildren2 = pRootNode2->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false);
                            int nCount = pChildren2->GetArrayElementCount();
                            KeyValues3* pIKData = nullptr;
                            for (int j = 0; j < nCount; ++j) {
                                KeyValues3* pElem = pChildren2->GetArrayElementChecked(j);
                                if (pElem && IsKV3ObjectOfClass(pElem, "IKData")) {
                                    pIKData = pElem;
                                    break;
                                }
                            }
                            if (!pIKData) {
                                pIKData = pChildren2->ArrayAddToTail();
                                SetKV3ObjectClass(pIKData, "IKData");
                            }
                            pIKData->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false)
                                ->ArrayAddToTail()
                                ->CopyFrom(pCur);
                            pRootChildren->ArrayRemoveElements(i, 1);
                            break;
                        }
                    }
                }
            }
        }
        it.Advance();
    }
    return 1;
}

int ConvertWeightListMasterMorphWeight(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x2923c0 (329B x3, 3-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        KeyValues3* pCur = it.Current();
        if (IsKV3ObjectOfClass(pCur, "WeightList")) {
            pCur->SetMemberFloat(CKV3MemberName(0x8080c818u, "master_morph_weight"), 1.0f);
        }
        it.Advance();
    }
    return 1;
}

int ConvertAnimEventPoweredRagdollPoseControl(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x292ca0 (578B x3, 3-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        KeyValues3* pCur = it.Current();
        if (IsKV3ObjectOfClass(pCur, "AnimEvent")) {
            const char* pszEventClass = pCur->GetMemberStringRaw(CKV3MemberName(0x6587a674u, "event_class"), "");
            if (strcmp(pszEventClass, "AE_NPC_START_POWERED_RAGDOLL") == 0) {
                if (KeyValues3* pKeys = pCur->FindMemberStatic(0x6f6bde18u, "event_keys")) {
                    bool bPose = pKeys->GetMemberBool(CKV3MemberName(0x13eceb3cu, "pose_control"), false);
                    pKeys->RemoveMember(CKV3MemberName(0x13eceb3cu, "pose_control"));
                    if (bPose) {
                        pKeys->SetMemberString(CKV3MemberName(0x71383b8cu, "pose_control_type"), "AbsolutePoseControl");
                    } else {
                        pKeys->SetMemberString(CKV3MemberName(0x71383b8cu, "pose_control_type"), "NoPoseControl");
                    }
                }
            }
        }
        it.Advance();
    }
    return 1;
}

int ConvertAnimationToAnimFile(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x292ef0 (382B x3, 3-chunk)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        if (IsKV3ObjectOfClass(it.Current(), "Animation")) {
            it.Current()->SetMemberString(CKV3MemberName(0x2b234708u, "_class"), "AnimFile");
            if (KeyValues3* pLoop = it.Current()->FindMemberStatic(0xeb5f9bb8u, "loop")) {
                pLoop->SetString("looping");
            }
        }
        it.Advance();
    }
    return 1;
}

int ConvertSequenceMarkupToAnimProxy(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x293170 (640B x3, 4-chunk)
    {
        CKV3TreeIterator it(pCtx->m_pRoot);
        while (it.IsValid()) {
            if (IsKV3ObjectOfClass(it.Current(), "SequenceMarkup")) {
                SetKV3ObjectClass(it.Current(), "AnimProxy");
            }
            it.Advance();
        }
    }
    KeyValues3* pRootNode = pCtx->m_pRoot->FindMemberStatic(0x44c28df7u, "rootNode");
    if (!pRootNode) {
        return 1;
    }
    KeyValues3* pChildren = pRootNode->FindMemberStatic(0x55ec7c72u, "children");
    if (!pChildren) {
        return 1;
    }
    int nMarkupIdx = FindKV3ArrayElementByClassEx(pChildren, "SequenceMarkupList", false);
    if (nMarkupIdx == -1) {
        return 1;
    }
    int nAnimIdx = FindKV3ArrayElementByClassEx(pChildren, "AnimationList", true);
    KeyValues3* pMarkupChildren = pChildren->GetArrayElementChecked(nMarkupIdx)
        ->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false);
    KeyValues3* pAnimChildren = pChildren->GetArrayElementChecked(nAnimIdx)
        ->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false);
    int nCount = pMarkupChildren->GetArrayElementCount();
    for (int i = 0; i < nCount; ++i) {
        KeyValues3* pSrc = pMarkupChildren->GetArrayElementChecked(i);
        pAnimChildren->ArrayAddToTail()->CopyFrom(pSrc);
    }
    pChildren->ArrayRemoveElements(nMarkupIdx, 1);
    return 1;
}

int ConvertMergeBlendListIntoAnimationList(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x2936e0 (416B x3, 3-chunk)
    KeyValues3* pRootNode = pCtx->m_pRoot->FindMemberStatic(0x44c28df7u, "rootNode");
    if (!pRootNode) {
        return 1;
    }
    KeyValues3* pChildren = pRootNode->FindMemberStatic(0x55ec7c72u, "children");
    if (!pChildren) {
        return 1;
    }
    int nBlendIdx = FindKV3ArrayElementByClassEx(pChildren, "BlendList", false);
    if (nBlendIdx == -1) {
        return 1;
    }
    KeyValues3* pBlendChildren = pChildren->GetArrayElementChecked(nBlendIdx)
        ->FindMemberStatic(0x55ec7c72u, "children");
    if (!pBlendChildren) {
        return 1;
    }
    int nAnimIdx = FindKV3ArrayElementByClassEx(pChildren, "AnimationList", true);
    KeyValues3* pAnimChildren = pChildren->GetArrayElementChecked(nAnimIdx)
        ->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false);
    int nCount = pBlendChildren->GetArrayElementCount();
    for (int i = 0; i < nCount; ++i) {
        KeyValues3* pSrc = pBlendChildren->GetArrayElementChecked(i);
        pAnimChildren->ArrayAddToTail()->CopyFrom(pSrc);
    }
    pChildren->ArrayRemoveElements(nBlendIdx, 1);
    return 1;
}

int ConvertAnimNameToName(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x293880 (585B x3, 3-chunk)
    const char* classes[] = {
        "AnimProxy",
        "1DBlend",
        "Anim",
        "AnimFile",
        "EmptyAnim",
    };
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        if (IsKV3ClassInList(it.Current(), classes, 5)) {
            if (KeyValues3* pAnimName = it.Current()->FindMemberStatic(0xcdaa37edu, "anim_name")) {
                CKV3MemberName nameKey(0x70e8f456u, "name");
                KeyValues3* pNode = it.Current();
                pNode->SetMemberString(nameKey, pAnimName->GetStringWithDefault(""));
                it.Current()->RemoveMember(pAnimName);
            }
        }
        it.Advance();
    }
    return 1;
}
