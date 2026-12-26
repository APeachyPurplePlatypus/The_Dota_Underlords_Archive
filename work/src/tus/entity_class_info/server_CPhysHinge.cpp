// src: server.dll:0x8a5440. The class info getter of CPhysHinge, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CPhysConstraint has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CPhysHinge;
class CPhysConstraint;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CPhysHinge_DataDescMap; // src: server.dll:0x11ba940; guess: name (the class's m_DataMap)
extern datamap_t g_CPhysConstraint_DataDescMap; // src: server.dll:0x11bb478; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CLogicalEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CPhysConstraint, CLogicalEntity, nullptr, "CPhysConstraint",
                            &SchemaClassBindingStorage<CPhysConstraint>::s_Binding, &g_CPhysConstraint_DataDescMap); // info server.dll:0x12b88d8
DECLARE_ENTITY_CLASS_INFO(CPhysHinge);

EntClassInfo_t* CPhysHinge_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CPhysConstraint_ClassInfo> s_info("phys_hinge", "CPhysHinge", "CPhysHinge",
        &SchemaClassBindingStorage<CPhysHinge>::s_Binding, &g_CPhysHinge_DataDescMap); // server.dll:0x12b8868
    return &s_info;
}

} // namespace ServerEntityClassInit
