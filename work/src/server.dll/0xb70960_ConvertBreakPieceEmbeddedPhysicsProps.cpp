// src: str "BreakPieceEmbedded", "children", "_class", "PhysicsHullFile", "PhysicsMeshFile", "PhysicsShapeCapsule",
//          "PhysicsShapeHull", "PhysicsShapeMesh", "PhysicsShapeSphere", "surface_prop", "collision_prop", "default",
//          "PhysicsHullFromRender"
//      server.dll:0xb70960, client.dll:0xabd780, host.dll:0x28e590 (858 B x3, 3-chunk)
// kv3lib ModelDoc format conversion: a BreakPieceEmbedded node that has no physics shape child but carries a
// non-default surface_prop / collision_prop gets a PhysicsHullFromRender child holding those two properties.
// The registered conversion name is not in the binary; the name below is descriptive.
// Recipe: tier1 area, 14.29 valve /Ob3 /fp:fast.

#include "../../include/source2/tier1/kv3.h"

int ConvertBreakPieceEmbeddedPhysicsProps(CKV3FormatConversionContext* pCtx) { // src: server.dll:0xb70960
    const char* apszPhysicsShapeClasses[] = {
        "PhysicsHullFile",
        "PhysicsMeshFile",
        "PhysicsShapeCapsule",
        "PhysicsShapeHull",
        "PhysicsShapeMesh",
        "PhysicsShapeSphere",
    };

    for (CKV3TreeIterator it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        KeyValues3* pKV = it.Current();
        if (!IsKV3ObjectOfClass(pKV, "BreakPieceEmbedded")) {
            continue;
        }
        bool bHasPhysicsShape = false;
        KeyValues3* pChildren = pKV->FindMemberStatic(0x55ec7c72u, "children");
        if (pChildren) {
            for (int i = 0; i < pChildren->GetArrayElementCount(); ++i) {
                KeyValues3* pChild = pChildren->GetArrayElementChecked(i);
                const char* pszClass = pChild->GetMemberStringRaw(CKV3MemberName(0x2b234708u, "_class"), "");
                for (int j = 0; j < sizeof(apszPhysicsShapeClasses) / sizeof(apszPhysicsShapeClasses[0]); ++j) {
                    if (!strcmp(pszClass, apszPhysicsShapeClasses[j])) {
                        bHasPhysicsShape = true;
                        break;
                    }
                }
                if (bHasPhysicsShape) {
                    break;
                }
            }
        }
        if (bHasPhysicsShape) {
            continue;
        }
        const char* pszSurfaceProp = pKV->GetMemberStringRaw(CKV3MemberName(0x5345f5c9u, "surface_prop"), "default");
        const char* pszCollisionProp = pKV->GetMemberStringRaw(CKV3MemberName(0x66caecddu, "collision_prop"), "default");
        if (V_stricmp_fast(pszSurfaceProp, "default") != 0 || V_stricmp_fast(pszCollisionProp, "default") != 0) {
            KeyValues3* pShape = pKV->FindOrCreateMember(CKV3MemberName(0x55ec7c72u, "children"), false)->ArrayAddToTail();
            SetKV3ObjectClass(pShape, "PhysicsHullFromRender");
            pShape->SetMemberString(CKV3MemberName(0x5345f5c9u, "surface_prop"), pszSurfaceProp);
            pShape->SetMemberString(CKV3MemberName(0x66caecddu, "collision_prop"), pszCollisionProp);
        }
    }
    return 1;
}
