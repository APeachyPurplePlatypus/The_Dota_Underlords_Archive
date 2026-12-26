// src: host.dll:0x2933f0 (ConvertAnimSequenceNameToAnimName), 0x293ad0 (ConvertAnimDelta),
//      0x294590 (ConvertSolveIKChainAnimNode)
//      str "sequence_name", "AnimFile", "AnimProxy", "AnimDelta", "Subtract",
//          "CSolveIKChainAnimNode", "m_IkChains" (3-DLL shared KV3 ModelDoc animation conversions)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_modeldoc_anim_conversions_v2.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

int ConvertAnimSequenceNameToAnimName(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x2933f0 (745B x3, 5-chunk)
    for (CKV3TreeIterator it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        if (IsKV3ObjectOfClass(it.Current(), "AnimFile") || IsKV3ObjectOfClass(it.Current(), "Anim")) {
            KeyValues3* pSeqName = it.Current()->FindMemberStatic(0xedd6cc81u, "sequence_name");
            if (pSeqName) {
                CUtlStringKV3 sName;
                pSeqName->GetString(&sName);
                if (sName.IsEmpty()) {
                    it.Current()->GetMemberString(CKV3MemberName(0x70e8f456u, "name"), &sName, "");
                }
                it.Current()->SetMemberString(CKV3MemberName(0xcdaa37edu, "anim_name"), sName.Get());
                it.Current()->RemoveMember(pSeqName);
            }
        } else if (IsKV3ObjectOfClass(it.Current(), "AnimProxy")) {
            KeyValues3* pSeqName = it.Current()->FindMemberStatic(0xedd6cc81u, "sequence_name");
            if (pSeqName) {
                CUtlStringKV3 sName;
                pSeqName->GetString(&sName);
                it.Current()->SetMemberString(CKV3MemberName(0xcdaa37edu, "anim_name"), sName.Get());
                it.Current()->RemoveMember(pSeqName);
            }
        }
    }
    return 1;
}

int ConvertAnimDelta(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x293ad0 (1692B x3, 5-chunk)
    for (CKV3TreeIterator it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        if (!IsKV3ObjectOfClass(it.Current(), "AnimDelta")) {
            continue;
        }
        KeyValues3* pCur = it.Current();
        SetKV3ObjectClass(pCur, "AnimFile");
        const char* pszAnimA = pCur->GetMemberStringRaw(CKV3MemberName(0x0edc8961u, "anim_name_a"), "");
        KeyValues3* pAnimA = nullptr;
        {
            CUtlStringKV3 sName;
            for (CKV3TreeIterator itSearch(pCtx->m_pRoot); itSearch.IsValid(); itSearch.Advance()) {
                if (IsKV3ObjectOfClass(itSearch.Current(), "AnimFile")) {
                    itSearch.Current()->GetMemberString(CKV3MemberName(0x70e8f456u, "name"), &sName, "");
                    if (V_stricmp_fast(sName.Get(), pszAnimA) == 0) {
                        pAnimA = itSearch.Current();
                        break;
                    }
                }
            }
        }
        const char* pszAnimB = pCur->GetMemberStringRaw(CKV3MemberName(0x23c504aau, "anim_name_b"), "");
        KeyValues3* pAnimB = nullptr;
        {
            CUtlStringKV3 sName;
            for (CKV3TreeIterator itSearch(pCtx->m_pRoot); itSearch.IsValid(); itSearch.Advance()) {
                if (IsKV3ObjectOfClass(itSearch.Current(), "AnimFile")) {
                    itSearch.Current()->GetMemberString(CKV3MemberName(0x70e8f456u, "name"), &sName, "");
                    if (V_stricmp_fast(sName.Get(), pszAnimB) == 0) {
                        pAnimB = itSearch.Current();
                        break;
                    }
                }
            }
        }
        pCur->SetMemberBool(
            CKV3MemberName(0xd14f889au, "delta"),
            pCur->GetMemberBool(CKV3MemberName(0x2c3c0489u, "composite"), false));
        pCur->SetMemberString(
            CKV3MemberName(0x0f20423fu, "source_filename"),
            pAnimA ? pAnimA->GetMemberStringRaw(CKV3MemberName(0x0f20423fu, "source_filename"), "") : "");
        KeyValues3* pSub = it.Current()->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"))->ArrayAddToTail();
        SetKV3ObjectClass(pSub, "Subtract");
        pSub->SetMemberString(CKV3MemberName(0x70e8f456u, "name"), "");
        pSub->SetMemberString(
            CKV3MemberName(0xcdaa37edu, "anim_name"),
            pAnimB ? pAnimB->GetMemberStringRaw(CKV3MemberName(0x70e8f456u, "name"), "") : "");
        pSub->SetMemberInt(CKV3MemberName(0x5336ef99u, "frame"), 0);
        pCur->RemoveMember(CKV3MemberName(0x0edc8961u, "anim_name_a"));
        pCur->RemoveMember(CKV3MemberName(0x23c504aau, "anim_name_b"));
        pCur->RemoveMember(CKV3MemberName(0x2c3c0489u, "composite"));
    }
    return 1;
}

int ConvertSolveIKChainAnimNode(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x294590 (746B x3, 3-chunk)
    for (CKV3TreeIterator it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        KeyValues3* pCur = it.Current();
        if (!IsKV3ObjectOfClass(pCur, "CSolveIKChainAnimNode")) {
            continue;
        }
        KeyValues3* pNewChains = new KeyValues3(1);
        KeyValues3* pOldChains = pCur->FindMemberStatic(0x520419e2u, "m_IkChains");
        KeyValues3* pElem = nullptr;
        for (KeyValues3::ArrayIter arrIt = pOldChains->GetArrayIter(); arrIt.GetCurrent(pElem); arrIt.Advance()) {
            CUtlStringKV3 sChain;
            pElem->GetString(&sChain);
            KeyValues3* pItem = pNewChains->ArrayAddToTail();
            pItem->SetMemberString(CKV3MemberName(0xf8fbd8bau, "m_IkChain"), sChain.Get());
            pItem->SetMemberString(CKV3MemberName(0x6e1c3117u, "m_SolverSettingSource"), "Default");
            pItem->SetMemberString(CKV3MemberName(0x1aea6f00u, "m_TargetSettingSource"), "Default");
        }
        pCur->RemoveMember(pOldChains);
        pCur->SetMemberCopy(CKV3MemberName(0x520419e2u, "m_IkChains"), pNewChains);
        delete pNewChains;
    }
    return 1;
}
