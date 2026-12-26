// src: host.dll:0x28d460 (ConvertAnimClassNames), 0x293070 (ConvertPhysicsFileReference), 0x2942a0 (RemoveKV3ObjectsOfClass)
//      str "PhysicsFileReference", "PhysicsFile", "AnimAlign", "PhysicsBodyMarkup" (3-DLL shared KV3 ModelDoc format conversions)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_modeldoc_conversions.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

struct ClassRenameEntry_t {
    const char* m_pszOldName;
    const char* m_pszNewName;
};

int ConvertAnimClassNames(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x28d460 (673B x3)
    ClassRenameEntry_t renames[] = {
        { "Align", "AnimAlign" },
        { "AnimCommonParams", "AnimBaseParams" },
        { "LinearDelta", "AnimLinearDelta" },
        { "Subtract", "AnimSubtract" },
        { "IkLockLocal", "AnimIkLockLocal" },
        { "AnimLayer", "AnimLayerBase" },
        { "AddLayer", "AnimAddLayer" },
        { "BlendLayerBase", "AnimBlendLayerBase" },
        { "BlendLayer", "AnimBlendLayer" },
        { "BlendLayerPoseParam", "AnimBlendLayerPoseParam" },
        { "AutoLayer", "AnimAutoLayer" },
        { "CycleOverride", "AnimCycleOverride" },
        { "SmoothLoop", "AnimSmoothLoop" },
        { "StartLoop", "AnimStartLoop" },
        { "Offset", "AnimOffset" },
        { "IKRig", "BaseIKRig" },
        { "PhysicsBoneMarkup", "PhysicsBodyMarkup" },
    };

    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        for (const ClassRenameEntry_t* pEntry = renames; pEntry != renames + 17; ++pEntry) {
            if (IsKV3ObjectOfClass(it.Current(), pEntry->m_pszOldName)) {
                SetKV3ObjectClass(it.Current(), pEntry->m_pszNewName);
            }
        }
        it.Advance();
    }
    return 1;
}

int ConvertPhysicsFileReference(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x293070 (253B x3)
    CKV3TreeIterator it(pCtx->m_pRoot);
    while (it.IsValid()) {
        if (IsKV3ObjectOfClass(it.Current(), "PhysicsFileReference")) {
            SetKV3ObjectClass(it.Current(), "PhysicsFile");
        }
        it.Advance();
    }
    return 1;
}

void RemoveKV3ObjectsOfClass(KeyValues3* pVal, const char* pszClassName) { // src: host.dll:0x2942a0 (205B x3)
    if (pVal->GetType() == 8) {
        for (int i = pVal->GetArrayElementCount() - 1; i >= 0; --i) {
            KeyValues3* pElem = pVal->GetArrayElementChecked(i);
            if (IsKV3ObjectOfClass(pElem, pszClassName)) {
                pVal->ArrayRemoveElements(i, 1);
            } else {
                RemoveKV3ObjectsOfClass(pElem, pszClassName);
            }
        }
    }
    for (int i = pVal->GetMemberCount() - 1; i >= 0; --i) {
        KeyValues3* pMember = pVal->GetMemberByIndex(i);
        if (IsKV3ObjectOfClass(pMember, pszClassName)) {
            pVal->RemoveMember(i);
        } else {
            RemoveKV3ObjectsOfClass(pMember, pszClassName);
        }
    }
}
