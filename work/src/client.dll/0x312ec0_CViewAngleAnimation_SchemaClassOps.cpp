// src: RTTI .?AVCViewAngleAnimation@@; schema class binding CViewAngleAnimation (sizeof 0x510; field 2 m_KeyFrames);
//      str "CViewAngleKeyFrame", "CUtlVector"
// client.dll:0x312ec0 (468 B) schema class ops of CViewAngleAnimation (ops 0, 2..6). The inline constructor calls
// C_BaseEntity() 0x7c41e0 and constructs the key-frame vector empty; op 0 registers the vector's type (CUtlVector of
// pointers to CViewAngleKeyFrame).
#include "source2/client_view_angle_animation.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CViewAngleAnimation::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pClass = pScope->FindType_DeclaredClass("CViewAngleKeyFrame");
    CSchemaType* pElement = pScope->FindType_Ptr(pClass);
    SchemaClassFieldStorage<CViewAngleAnimation>::s_Fields[2].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<CViewAngleKeyFrame*>), alignof(CUtlVector<CViewAngleKeyFrame*>),
        sizeof(CViewAngleKeyFrame*), pElement, &CSchemaUtlVectorManipulator<CUtlVector<CViewAngleKeyFrame*>, CViewAngleKeyFrame*>::s_Manipulator);
}
template void* SchemaVirtualClassOpsWithFieldTypes<CViewAngleAnimation>(int, void*, const void*);
