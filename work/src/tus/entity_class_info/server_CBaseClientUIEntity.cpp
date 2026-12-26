// src: server.dll:0x9bde0. The class info getter of CBaseClientUIEntity, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseModelEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CBaseClientUIEntity;
class CBaseModelEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CBaseClientUIEntity_DataDescMap; // src: server.dll:0x113a048; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseModelEntity_DataDescMap; // src: server.dll:0x117cac0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseModelEntity, CBaseEntity, "basemodelentity", "CBaseModelEntity",
                            &SchemaClassBindingStorage<CBaseModelEntity>::s_Binding, &g_CBaseModelEntity_DataDescMap); // info server.dll:0x1298aa8
DECLARE_ENTITY_CLASS_INFO(CBaseClientUIEntity);

EntClassInfo_t* CBaseClientUIEntity_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseModelEntity_ClassInfo> s_info(nullptr, "CBaseClientUIEntity", "CBaseClientUIEntity",
        &SchemaClassBindingStorage<CBaseClientUIEntity>::s_Binding, &g_CBaseClientUIEntity_DataDescMap); // server.dll:0x1298ae0
    return &s_info;
}

} // namespace ServerEntityClassInit
