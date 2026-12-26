// src: RTTI .?AVC_PoseController@@; schema class binding C_PoseController (sizeof 0x530; fields 5 m_nFModType and 14
//      m_PoseTransitionValue); str "PoseController_FModType_t", "CInterpolatedValue"
// client.dll:0x29b7c0 (568 B) schema class ops of C_PoseController (ops 0, 2..6). The inline constructor calls
// C_BaseEntity() 0x7c41e0, zeroes the nine networked members, invalidates the four prop handles, constructs the
// transition value and clears m_fCurrentFMod.
#include "source2/client_pose_controller.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void C_PoseController::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_PoseController> Fields_t;
    Fields_t::s_Fields[5].m_pSchemaType = pScope->FindType_DeclaredEnum("PoseController_FModType_t");
    Fields_t::s_Fields[14].m_pSchemaType = pScope->FindType_DeclaredClass("CInterpolatedValue");
}
template void* SchemaVirtualClassOpsWithFieldTypes<C_PoseController>(int, void*, const void*);
