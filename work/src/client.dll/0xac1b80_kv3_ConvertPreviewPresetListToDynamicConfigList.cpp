// src: str "PreviewPresetList", "DynamicConfigList", "PreviewPreset", "rootNode", "children"
//      client.dll:0xac1b80, host.dll:0x292990, server.dll:0xb74d60 (775 B x3, 3-chunk); KV3 ModelDoc format conversion
// Same translation unit as work/src/tus/kv3_modeldoc_conversions.cpp (ConvertAnimClassNames host 0x28d460,
// ConvertPhysicsFileReference host 0x293070, RemoveKV3ObjectsOfClass host 0x2942a0): the TU is included unchanged
// below so RemoveKV3ObjectsOfClass is defined in this TU, as in the shipped build, where it is inlined one level
// into this conversion. The call is written plainly; the inlining comes from the area recipe.
// Recipe: tier1 area, 14.29 valve /Ob3 /fp:fast (work/notes/recipe-adoption-2026-11-28.md); without /Ob3 the
// recursive helper stays out of line (572 B).
// Note for the coordinator: fold this function into work/src/tus/kv3_modeldoc_conversions.cpp when that TU is
// next rebound, and rebind these rows to it.

#include "../tus/kv3_modeldoc_conversions.cpp"

// FUN_ name: the conversion's registered name is not in the binary; behaviour: moves the children of the
// root "PreviewPresetList" node into a (created on demand) "DynamicConfigList" node, converting each
// "PreviewPreset" with ConvertEditorDynamicConfig, then strips every "PreviewPresetList" object.
int FUN_00ac1b80(CKV3FormatConversionContext* pCtx) {
    KeyValues3* pRootNode = pCtx->m_pRoot->FindMemberStatic(0x44c28df7u, "rootNode");
    KeyValues3* pRootChildren = pRootNode->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false);
    int nCount = pRootChildren->GetArrayElementCount();
    for (int i = 0; i < nCount; ++i) {
        KeyValues3* pPresetList = pRootChildren->GetArrayElementChecked(i);
        if (pPresetList && IsKV3ObjectOfClass(pPresetList, "PreviewPresetList")) {
            KeyValues3* pPresets = pPresetList->FindMemberStatic(0x55ec7c72u, "children");
            if (!pPresets) {
                return 1;
            }
            KeyValues3* pNode = pCtx->m_pRoot->FindMemberStatic(0x44c28df7u, "rootNode");
            KeyValues3* pChildren = pNode->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false);
            KeyValues3* pConfigList = nullptr;
            int nChildCount = pChildren->GetArrayElementCount();
            for (int j = 0; j < nChildCount; ++j) {
                KeyValues3* pChild = pChildren->GetArrayElementChecked(j);
                if (pChild && IsKV3ObjectOfClass(pChild, "DynamicConfigList")) {
                    pConfigList = pChild;
                    break;
                }
            }
            if (!pConfigList) {
                pConfigList = pChildren->ArrayAddToTail();
                SetKV3ObjectClass(pConfigList, "DynamicConfigList");
            }
            KeyValues3* pConfigs = pConfigList->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false);
            KeyValues3::ArrayIter it = pPresets->GetArrayIter();
            KeyValues3* pPreset = nullptr;
            while (it.GetCurrent(pPreset)) {
                KeyValues3* pConfig = pConfigs->ArrayAddToTail();
                if (IsKV3ObjectOfClass(pPreset, "PreviewPreset")) {
                    ConvertEditorDynamicConfig(pPreset, pConfig);
                } else {
                    pConfig->CopyFrom(pPreset);
                }
                it.Advance();
            }
            RemoveKV3ObjectsOfClass(pCtx->m_pRoot, "PreviewPresetList");
            return 1;
        }
    }
    return 1;
}
