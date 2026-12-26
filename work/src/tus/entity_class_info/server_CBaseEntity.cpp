// src: server.dll:0xa3bd0. The class info getter of CBaseEntity, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CGameEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CBaseEntity;
class CGameEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CBaseEntity_DataDescMap; // src: server.dll:0x118d388; guess: name (the class's m_DataMap)

CEntityClass* GetEntityClass_CEntityInstance(); // src: server.dll:0xb275f0 (entity library)
struct CEntityInstance_ClassInfo {
    static EntClassInfo_t* GetEntityClassInfo() { return GetEntityClass_CEntityInstance()->m_pClassInfo; }
};
IMPLEMENT_ENTITY_CLASS_INFO(CGameEntity, CEntityInstance, nullptr, "CGameEntity",
                            &SchemaClassBindingStorage<CGameEntity>::s_Binding, nullptr); // info server.dll:0x1298a28
DECLARE_ENTITY_CLASS_INFO(CBaseEntity);

EntClassInfo_t* CBaseEntity_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CGameEntity_ClassInfo> s_info(nullptr, "CBaseEntity", "CBaseEntity",
        &SchemaClassBindingStorage<CBaseEntity>::s_Binding, &g_CBaseEntity_DataDescMap); // server.dll:0x1298a68
    return &s_info;
}

} // namespace ServerEntityClassInit
