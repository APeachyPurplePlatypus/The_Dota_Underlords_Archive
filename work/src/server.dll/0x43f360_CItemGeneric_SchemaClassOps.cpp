// src: schema CItemGeneric (server.dll binding, 0x9e8 B), CItemGenericTriggerHelper (0x640 B);
//      RTTI .?AVCItemGeneric@@ / .?AVCItemGenericTriggerHelper@@ (vtable 0xf43a50);
//      str "CItemGeneric", "CItemGenericTriggerHelper", "CHandle"
// server.dll:0x43f360 (368 B) schema class ops of CItemGenericTriggerHelper
// server.dll:0x43f4d0 (276 B) schema class ops of CItemGeneric
// Op 0 registers the one templated field type of each class (the CHandle to the other class).
#include "source2/server_item_generic.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CItemGenericTriggerHelper::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pClass = pScope->FindType_DeclaredClass("CItemGeneric");
    SchemaAtomicTypeStorage<CHandle<CItemGeneric> >::s_pType =
        pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CItemGeneric>), alignof(CHandle<CItemGeneric>), pClass);
}

inline void CItemGeneric::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pClass = pScope->FindType_DeclaredClass("CItemGenericTriggerHelper");
    SchemaAtomicTypeStorage<CHandle<CItemGenericTriggerHelper> >::s_pType =
        pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CItemGenericTriggerHelper>),
                                 alignof(CHandle<CItemGenericTriggerHelper>), pClass);
}

template void* SchemaVirtualClassOpsWithFieldTypes<CItemGenericTriggerHelper>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CItemGeneric>(int, void*, const void*);
