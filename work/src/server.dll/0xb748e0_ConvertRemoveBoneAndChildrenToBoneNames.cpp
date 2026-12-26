// src: str "RenderMeshFile", "VSNAPFile", "children", "RemoveBoneAndChildren", "bone_name", "bone_names"
//      server.dll:0xb748e0, client.dll:0xac1700, host.dll:0x292510 (1138 B x3, 3-chunk)
// kv3lib ModelDoc format conversion: the single-bone RemoveBoneAndChildren children of a RenderMeshFile / VSNAPFile
// node are merged into one RemoveBoneAndChildren child with a bone_names array.
// The registered conversion name is not in the binary; the name below is descriptive.
// Recipe: tier1 area, 14.29 valve /Ob3 /fp:fast.

#include "../../include/source2/tier1/kv3.h"

int ConvertRemoveBoneAndChildrenToBoneNames(CKV3FormatConversionContext* pCtx) { // src: server.dll:0xb748e0
    for (CKV3TreeIterator it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        KeyValues3* pKV = it.Current();
        if (!IsKV3ObjectOfClass(pKV, "RenderMeshFile") && !IsKV3ObjectOfClass(pKV, "VSNAPFile")) {
            continue;
        }
        KeyValues3* pChildren = pKV->FindMemberStatic(0x55ec7c72u, "children");
        if (!pChildren) {
            continue;
        }
        int nChildren = pChildren->GetArrayElementCount();
        CUtlVectorKV3<CUtlString> vecBoneNames(0, nChildren);
        for (int i = nChildren - 1; i >= 0; --i) {
            KeyValues3* pChild = pChildren->GetArrayElementChecked(i);
            if (!IsKV3ObjectOfClass(pChild, "RemoveBoneAndChildren")) {
                continue;
            }
            if (pChild->FindMemberStatic(0x4790461fu, "bone_name")) {
                const char* pszBoneName = pChild->GetMemberStringRaw(CKV3MemberName(0x4790461fu, "bone_name"), "");
                if (pszBoneName && *pszBoneName) {
                    vecBoneNames.AddToTail(pszBoneName);
                }
            }
            pChildren->ArrayRemoveElements(i, 1);
        }
        if (vecBoneNames.Count()) {
            KeyValues3* pRemove = pChildren->ArrayAddToTail();
            SetKV3ObjectClass(pRemove, "RemoveBoneAndChildren");
            KeyValues3* pBoneNames = pRemove->FindOrCreateMember(CKV3MemberName(0x912d8f6eu, "bone_names"), false);
            for (int i = vecBoneNames.Count() - 1; i >= 0; --i) {
                pBoneNames->ArrayAddToTail()->SetString(vecBoneNames[i].Get());
            }
        }
    }
    return 1;
}
