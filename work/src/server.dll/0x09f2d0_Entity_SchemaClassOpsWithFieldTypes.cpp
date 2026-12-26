// src: RTTI .?AVCPointClientUIWorldPanel@@, .?AVCPostProcessingVolume@@, .?AVCLogicCase@@, .?AVCSceneListManager@@,
//      .?AVCRagdollProp@@; schema class bindings of the same names (ops function at binding +0x68:
//      work/cal/so1/symmap_server.dll.json); str "CUtlSymbolLarge", "CUtlVector", "CStrongHandle",
//      "InfoForResourceTypeCPostProcessingResource", "CVariantDefaultAllocator", "CVariantBase",
//      "CEntityOutputTemplate", "CSceneListManager", "CHandle", "Vector", "QAngle"
// Schema class ops (ops 0, 2..6) of five entity classes whose constructors are out of line:
//   server.dll:0x9f2d0  (312 B) CPointClientUIWorldPanel (constructor 0x9e450)
//   server.dll:0x3d4400 (276 B) CPostProcessingVolume    (constructor 0x3d39f0)
//   server.dll:0x88a400 (304 B) CLogicCase               (constructor 0x88a530)
//   server.dll:0x947ad0 (332 B) CSceneListManager        (constructor 0x947c20)
//   server.dll:0x441890 (384 B) CRagdollProp             (constructor 0x8bfda0)
// Op 0 registers the templated field types of each class in declaration order.
#include "source2/server_point_clientui_world_panel.h"
#include "source2/server_postprocessing.h"
#include "source2/server_logic_case.h"
#include "source2/server_scene_list_manager.h"
#include "source2/resource_strong_handle.h"
#include "source2/entity_io.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CPointClientUIWorldPanel::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pElement = pScope->FindType_Atomic("CUtlSymbolLarge", sizeof(CUtlSymbolLarge), alignof(CUtlSymbolLarge));
    SchemaAtomicTypeStorage<CUtlVector<CUtlSymbolLarge> >::s_pType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<CUtlSymbolLarge>), alignof(CUtlVector<CUtlSymbolLarge>), sizeof(CUtlSymbolLarge),
        pElement, &CSchemaUtlVectorManipulator<CUtlVector<CUtlSymbolLarge>, CUtlSymbolLarge>::s_Manipulator);
}

inline void CPostProcessingVolume::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pClass = pScope->FindType_DeclaredClass("InfoForResourceTypeCPostProcessingResource");
    SchemaAtomicTypeStorage<CStrongHandle<InfoForResourceTypeCPostProcessingResource> >::s_pType =
        pScope->FindType_AtomicT("CStrongHandle", sizeof(CStrongHandle<InfoForResourceTypeCPostProcessingResource>),
                                 alignof(CStrongHandle<InfoForResourceTypeCPostProcessingResource>), pClass);
}

inline void CLogicCase::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef CVariantBase<CVariantDefaultAllocator> Variant_t;
    CSchemaType* pAllocator = pScope->FindType_DeclaredClass("CVariantDefaultAllocator");
    CSchemaType* pVariant = pScope->FindType_AtomicT("CVariantBase", sizeof(Variant_t), alignof(Variant_t), pAllocator);
    SchemaAtomicTypeStorage<CEntityOutputTemplate<Variant_t> >::s_pType =
        pScope->FindType_AtomicT("CEntityOutputTemplate", sizeof(CEntityOutputTemplate<Variant_t>),
                                 alignof(CEntityOutputTemplate<Variant_t>), pVariant);
}

inline void CSceneListManager::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef CHandle<CSceneListManager> Handle_t;
    CSchemaType* pClass = pScope->FindType_DeclaredClass("CSceneListManager");
    CSchemaType* pElement = pScope->FindType_AtomicT("CHandle", sizeof(Handle_t), alignof(Handle_t), pClass);
    SchemaAtomicTypeStorage<CUtlVector<Handle_t> >::s_pType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<Handle_t>), alignof(CUtlVector<Handle_t>), sizeof(Handle_t), pElement,
        &CSchemaUtlVectorManipulator<CUtlVector<Handle_t>, Handle_t>::s_Manipulator);
}

inline void CRagdollProp::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pVector = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
    SchemaAtomicTypeStorage<CUtlVector<Vector> >::s_pType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<Vector>), alignof(CUtlVector<Vector>), sizeof(Vector), pVector,
        &CSchemaUtlVectorManipulator<CUtlVector<Vector>, Vector>::s_Manipulator);
    CSchemaType* pAngle = pScope->FindType_Atomic("QAngle", sizeof(QAngle), alignof(QAngle));
    SchemaAtomicTypeStorage<CUtlVector<QAngle> >::s_pType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<QAngle>), alignof(CUtlVector<QAngle>), sizeof(QAngle), pAngle,
        &CSchemaUtlVectorManipulator<CUtlVector<QAngle>, QAngle>::s_Manipulator);
}

template void* SchemaVirtualClassOpsWithFieldTypes<CPointClientUIWorldPanel>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPostProcessingVolume>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CLogicCase>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CSceneListManager>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CRagdollProp>(int, void*, const void*);
