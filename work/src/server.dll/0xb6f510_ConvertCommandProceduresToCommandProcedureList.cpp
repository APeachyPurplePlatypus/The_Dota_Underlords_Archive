// src: str "rootNode", "children", "CommandProcedure", "CommandProcedureList", "_class"
//      server.dll:0xb6f510, client.dll:0xabc330, host.dll:0x28d140 (795 B x3, 10-chunk)
// kv3lib format conversion: the CommandProcedure children of rootNode are moved into one new CommandProcedureList
// child (its "children" array receives them in their original order).
// The registered conversion name is not in the binary; the name below is descriptive.
// Recipe: tier1 area, 14.29.30148 valve /Ob3 /fp:fast.

#include "../../include/source2/tier1/kv3.h"

int ConvertCommandProceduresToCommandProcedureList(CKV3FormatConversionContext* pCtx) { // src: server.dll:0xb6f510
    KeyValues3* pRootNode = pCtx->m_pRoot->FindMemberStatic(0x44c28df7u, "rootNode");
    if (!pRootNode) {
        return 1;
    }
    KeyValues3* pChildren = pRootNode->FindMemberStatic(0x55ec7c72u, "children");
    if (!pChildren) {
        return 1;
    }
    CUtlVectorKV3<KeyValues3> vecProcedures(0, 0);
    for (int i = 0; i < pChildren->GetArrayElementCount();) {
        KeyValues3* pChild = pChildren->GetArrayElementChecked(i);
        if (IsKV3ObjectOfClass(pChild, "CommandProcedure")) {
            vecProcedures.AddToTail(*pChild);
            pChildren->ArrayRemoveElements(i, 1);
        } else {
            ++i;
        }
    }
    if (vecProcedures.Count()) {
        KeyValues3* pList = pChildren->ArrayAddToTail();
        pList->SetMemberString(CKV3MemberName(0x2b234708u, "_class"), "CommandProcedureList");
        KeyValues3* pListChildren = pList->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false);
        for (KeyValues3& procedure : vecProcedures) {
            pListChildren->ArrayAddToTail()->CopyFrom(&procedure);
        }
    }
    return 1;
}
