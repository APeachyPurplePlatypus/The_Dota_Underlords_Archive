// src: server.dll:0x936800. The class info getter of CSceneEntity, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CPointEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CSceneEntity;
class CPointEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CSceneEntity_DataDescMap; // src: server.dll:0x11deaf8; guess: name (the class's m_DataMap)
extern datamap_t g_CPointEntity_DataDescMap; // src: server.dll:0x1156be0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CPointEntity, CBaseEntity, nullptr, "CPointEntity",
                            &SchemaClassBindingStorage<CPointEntity>::s_Binding, &g_CPointEntity_DataDescMap); // info server.dll:0x12a7d58
DECLARE_ENTITY_CLASS_INFO(CSceneEntity);

EntClassInfo_t* CSceneEntity_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CPointEntity_ClassInfo> s_info("scripted_scene", "CSceneEntity", "CSceneEntity",
        &SchemaClassBindingStorage<CSceneEntity>::s_Binding, &g_CSceneEntity_DataDescMap); // server.dll:0x12bbd68
    return &s_info;
}

} // namespace ServerEntityClassInit
