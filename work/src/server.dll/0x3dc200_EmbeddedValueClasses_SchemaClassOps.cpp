// src: schema fogparams_t (sizeof 0x60), CNetworkViewOffsetVector (0x60), CCollisionProperty (0xa8) in
//      work/schemas/server.dll.json; RTTI .?AUfogparams_t@@, .?AVCCollisionProperty@@; str "VPhysicsCollisionAttribute_t",
//      "SolidType_t", "SurroundingBoundsType_t".
// Schema class ops of three embedded value classes whose constructor and copy assignment are out of line: explicit
// instantiations of the shared templates.
//   server.dll:0x3dd880 (188 B) fogparams_t (static binding, trivial destructor)
//   server.dll:0x44cc00 (188 B) CNetworkViewOffsetVector (static binding, trivial destructor)
//   server.dll:0x3dc200 (316 B) CCollisionProperty: op 0 registers the collision attribute class and the two enums (fields 0,
//                     4, 6); op 3 is `delete` (null test, the empty destructor re-stores the vtable, sized free);
//                     op 6 is the virtual Schema_DynamicBinding of slot 0.
// The sized free is the out-of-line `operator delete(void*, size_t)`, hence the define below.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"
#include "source2/client_wrapped_interpolated_var.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CCollisionProperty::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CCollisionProperty>::s_Fields[0].m_pSchemaType =
        pScope->FindType_DeclaredClass("VPhysicsCollisionAttribute_t");
    SchemaClassFieldStorage<CCollisionProperty>::s_Fields[4].m_pSchemaType = pScope->FindType_DeclaredEnum("SolidType_t");
    SchemaClassFieldStorage<CCollisionProperty>::s_Fields[6].m_pSchemaType =
        pScope->FindType_DeclaredEnum("SurroundingBoundsType_t");
}

template void* SchemaClassBindingOps<fogparams_t>(int, void*, const void*);
template void* SchemaClassBindingOps<CNetworkViewOffsetVector>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CCollisionProperty>(int, void*, const void*);
