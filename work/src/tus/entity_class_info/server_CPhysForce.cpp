// src: server.dll:0x89e7c0. The class info getter of CPhysForce, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CPointEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CPhysForce;
class CPointEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CPhysForce_DataDescMap; // src: server.dll:0x11bd6e0; guess: name (the class's m_DataMap)
extern datamap_t g_CPointEntity_DataDescMap; // src: server.dll:0x1156be0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CPointEntity, CBaseEntity, nullptr, "CPointEntity",
                            &SchemaClassBindingStorage<CPointEntity>::s_Binding, &g_CPointEntity_DataDescMap); // info server.dll:0x12a7d58
DECLARE_ENTITY_CLASS_INFO(CPhysForce);

EntClassInfo_t* CPhysForce_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CPointEntity_ClassInfo> s_info(nullptr, "CPhysForce", "CPhysForce",
        &SchemaClassBindingStorage<CPhysForce>::s_Binding, &g_CPhysForce_DataDescMap); // server.dll:0x12b89f0
    return &s_info;
}

} // namespace ServerEntityClassInit
