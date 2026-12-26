// src: client.dll:0x90ac0. The class info getter of C_BaseEntity, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// C_GameEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class C_BaseEntity;
class C_GameEntity;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_C_BaseEntity_DataDescMap; // src: client.dll:0x10908a8; guess: name (the class's m_DataMap)

CEntityClass* GetEntityClass_CEntityInstance(); // src: client.dll:0xa550e0 (entity library)
struct CEntityInstance_ClassInfo {
    static EntClassInfo_t* GetEntityClassInfo() { return GetEntityClass_CEntityInstance()->m_pClassInfo; }
};
IMPLEMENT_ENTITY_CLASS_INFO(C_GameEntity, CEntityInstance, nullptr, "C_GameEntity",
                            &SchemaClassBindingStorage<C_GameEntity>::s_Binding, nullptr); // info client.dll:0x1131788
DECLARE_ENTITY_CLASS_INFO(C_BaseEntity);

EntClassInfo_t* C_BaseEntity_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<C_GameEntity_ClassInfo> s_info(nullptr, "C_BaseEntity", "C_BaseEntity",
        &SchemaClassBindingStorage<C_BaseEntity>::s_Binding, &g_C_BaseEntity_DataDescMap); // client.dll:0x11317c8
    return &s_info;
}

} // namespace ClientEntityClassInit
