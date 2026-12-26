// src: server.dll:0x3d5cb0. The class info getter of CLogicalEntity, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CServerOnlyEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CLogicalEntity;
class CServerOnlyEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CLogicalEntity_DataDescMap; // src: server.dll:0x118d350; guess: name (the class's m_DataMap)
extern datamap_t g_CServerOnlyEntity_DataDescMap; // src: server.dll:0x118d318; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CServerOnlyEntity, CBaseEntity, nullptr, "CServerOnlyEntity",
                            &SchemaClassBindingStorage<CServerOnlyEntity>::s_Binding, &g_CServerOnlyEntity_DataDescMap); // info server.dll:0x12a85f8
DECLARE_ENTITY_CLASS_INFO(CLogicalEntity);

EntClassInfo_t* CLogicalEntity_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CServerOnlyEntity_ClassInfo> s_info(nullptr, "CLogicalEntity", "CLogicalEntity",
        &SchemaClassBindingStorage<CLogicalEntity>::s_Binding, &g_CLogicalEntity_DataDescMap); // server.dll:0x12a8638
    return &s_info;
}

} // namespace ServerEntityClassInit
