// src: host.dll:0x299b10 (ConvertIKRigToControlRigData), 0x29a3a0 (ConvertIKDataJointConstraintData),
//      0x29a5e0 (ConvertPropDataToBehaviors)
//      str "ikrig", "m_ChainData", "m_JointConstraintPairs", "m_ControlRigData", "ikdata", "m_IKChains",
//          "m_JointConstraintData", "m_pJointConstraintData", "prop_data", "ai_model_info",
//          "vr_carry_type", "explosion_behavior" (3-DLL shared KV3 ModelDoc IK & PropData conversions)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_modeldoc_ik_prop_conversions.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

int ConvertIKRigToControlRigData(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x299b10 (590B x3, 5-chunk)
    KeyValues3* pIKRig = pCtx->m_pRoot->FindMemberStatic(0xe49efc78u, "ikrig");
    if (!pIKRig) {
        return 1;
    }
    if (KeyValues3* pChains = pIKRig->FindMemberStatic(0xea09a542u, "m_ChainData")) {
        KeyValues3* pChain = nullptr;
        for (KeyValues3::ArrayIter it = pChains->GetArrayIter(); it.GetCurrent(pChain); it.Advance()) {
            if (KeyValues3* pPairs = pChain->FindMemberStatic(0xd42f4f40u, "m_JointConstraintPairs")) {
                KeyValues3* pPair = nullptr;
                for (KeyValues3::ArrayIter it2 = pPairs->GetArrayIter(); it2.GetCurrent(pPair); it2.Advance()) {
                    KeyValues3* pBone = pPair->FindOrCreateMember(CKV3MemberName(0xbc6ebe76u, "m_Bone"));
                    pBone->SetMemberString(
                        CKV3MemberName(0x898ab0d4u, "m_Name"),
                        pPair->GetMemberStringRaw(CKV3MemberName(0xb4729b4fu, "m_JointName"), ""));
                }
            }
        }
    }
    KeyValues3* pIKData = pCtx->m_pRoot->FindOrCreateMember(CKV3MemberName(0x6b6883f4u, "ikdata"));
    KeyValues3* pControlRig = pIKData->FindOrCreateMember(CKV3MemberName(0x4ce4fbb1u, "m_ControlRigData"));
    pControlRig->CopyFrom(pIKRig);
    return 1;
}

int ConvertIKDataJointConstraintData(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x29a3a0 (573B x3, 4-chunk)
    KeyValues3* pIKData = pCtx->m_pRoot->FindMemberStatic(0x6b6883f4u, "ikdata");
    if (!pIKData) {
        return 1;
    }
    KeyValues3* pIKChains = pIKData->FindMemberStatic(0x520419e2u, "m_IKChains");
    if (!pIKChains) {
        return 1;
    }
    KeyValues3* pChain = nullptr;
    for (KeyValues3::ArrayIter it = pIKChains->GetArrayIter(); it.GetCurrent(pChain); it.Advance()) {
        if (KeyValues3* pJoints = pChain->FindMemberStatic(0xa3764bcdu, "m_Joints")) {
            KeyValues3* pJoint = nullptr;
            for (KeyValues3::ArrayIter it2 = pJoints->GetArrayIter(); it2.GetCurrent(pJoint); it2.Advance()) {
                KeyValues3* pNewData = pJoint->FindOrCreateMember(CKV3MemberName(0x0a30d05du, "m_JointConstraintData"));
                KeyValues3* pOldData = pJoint->FindMemberStatic(0xc91c100eu, "m_pJointConstraintData");
                if (pOldData->GetType() != 1) {
                    KeyValues3* pDst = pNewData->ArrayAddToTail();
                    pDst->CopyFrom(pOldData);
                }
            }
        }
    }
    return 1;
}

int ConvertPropDataToBehaviors(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x29a5e0 (927B x3, 3-chunk)
    KeyValues3* pPropData = pCtx->m_pRoot->FindMemberStatic(0x2202d152u, "prop_data");
    if (!pPropData) {
        return 1;
    }
    bool bBlockLOS = pPropData->GetMemberBool(CKV3MemberName(0x5a49ad0au, "blockLOS"), false);
    bool bAIWalkable = pPropData->GetMemberBool(CKV3MemberName(0x3e2e1624u, "AIWalkable"), false);
    if (bBlockLOS || bAIWalkable) {
        KeyValues3* pAI = pCtx->m_pRoot->FindOrCreateMember(CKV3MemberName(0x15cc9321u, "ai_model_info"));
        pAI->SetMemberBool(CKV3MemberName(0x5a49ad0au, "blockLOS"), bBlockLOS);
        pAI->SetMemberBool(CKV3MemberName(0x3e2e1624u, "AIWalkable"), bAIWalkable);
    }
    int nCarryType = pPropData->GetMemberInt(CKV3MemberName(0xc1da790fu, "carry_type"), -1);
    if (nCarryType != -1) {
        KeyValues3* pCarry = pCtx->m_pRoot->FindOrCreateMember(CKV3MemberName(0xdd21b001u, "vr_carry_type"));
        pCarry->SetMemberInt(CKV3MemberName(0xc1da790fu, "carry_type"), nCarryType);
    }
    const char* pszExpType = pPropData->GetMemberStringRaw(CKV3MemberName(0xaab19a09u, "explosion_type"), "");
    float flExpDamage = pPropData->GetMemberFloat(CKV3MemberName(0x9790ac1du, "explosive_damage"), -1.0f);
    float flExpRadius = pPropData->GetMemberFloat(CKV3MemberName(0x02b39287u, "explosive_radius"), -1.0f);
    float flExpDelay = pPropData->GetMemberFloat(CKV3MemberName(0x3ef51519u, "explosion_delay"), -1.0f);
    const char* pszExpBuildup = pPropData->GetMemberStringRaw(CKV3MemberName(0xbadb1bcau, "explosion_buildup"), "");
    if ((pszExpType && pszExpType[0]) || flExpDamage > 0.0f || flExpRadius > 0.0f || flExpDelay > 0.0f || (pszExpBuildup && pszExpBuildup[0])) {
        KeyValues3* pExp = pCtx->m_pRoot->FindOrCreateMember(CKV3MemberName(0x9f2ca2fcu, "explosion_behavior"));
        pExp->SetMemberString(CKV3MemberName(0xaab19a09u, "explosion_type"), pszExpType);
        pExp->SetMemberFloat(CKV3MemberName(0x9790ac1du, "explosive_damage"), flExpDamage);
        pExp->SetMemberFloat(CKV3MemberName(0x02b39287u, "explosive_radius"), flExpRadius);
        pExp->SetMemberFloat(CKV3MemberName(0x3ef51519u, "explosion_delay"), flExpDelay);
        pExp->SetMemberString(CKV3MemberName(0xbadb1bcau, "explosion_buildup"), pszExpBuildup);
    }
    return 1;
}
