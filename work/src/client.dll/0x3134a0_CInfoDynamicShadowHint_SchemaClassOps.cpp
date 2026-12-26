// src: RTTI .?AVCInfoDynamicShadowHint@@, .?AVCInfoDynamicShadowHintBox@@ (client.dll); schema class bindings of the
//      same names (static-member table of CInfoDynamicShadowHint at client.dll 0x10ae070); str "CInfoDynamicShadowHint",
//      "CUtlVector"
// client.dll:0x3134a0 (488 B) schema class ops of CInfoDynamicShadowHint (ops 0, 2..6; op 0 registers the type of the
// static list of all hints, a CUtlVector of pointers to the class) and 0x313690 (227 B) of CInfoDynamicShadowHintBox
// (ops 2..6). Both constructors are inline (C_BaseEntity() 0x7c41e0, then the member initialisers).
#include "source2/client_info_dynamic_shadow_hint.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CInfoDynamicShadowHint::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pClass = pScope->FindType_DeclaredClass("CInfoDynamicShadowHint");
    CSchemaType* pElement = pScope->FindType_Ptr(pClass);
    SchemaClassStaticFieldStorage<CInfoDynamicShadowHint>::s_StaticFields[0].m_pSchemaType =
        pScope->FindType_AtomicCollectionOfT(
            "CUtlVector", sizeof(CUtlVector<CInfoDynamicShadowHint*>), alignof(CUtlVector<CInfoDynamicShadowHint*>),
            sizeof(CInfoDynamicShadowHint*), pElement,
            &CSchemaUtlVectorManipulator<CUtlVector<CInfoDynamicShadowHint*>, CInfoDynamicShadowHint*>::s_Manipulator);
}
template void* SchemaVirtualClassOpsWithFieldTypes<CInfoDynamicShadowHint>(int, void*, const void*);
template void* SchemaVirtualClassOps<CInfoDynamicShadowHintBox>(int, void*, const void*);
