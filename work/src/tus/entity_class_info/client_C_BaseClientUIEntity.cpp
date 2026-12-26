// src: client.dll:0x74150. The class info getter of C_BaseClientUIEntity, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// C_BaseModelEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class C_BaseClientUIEntity;
class C_BaseModelEntity;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_C_BaseClientUIEntity_DataDescMap; // src: client.dll:0x10529b8; guess: name (the class's m_DataMap)
extern datamap_t g_C_BaseModelEntity_DataDescMap; // src: client.dll:0x107d240; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(C_BaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseModelEntity, C_BaseEntity, "basemodelentity", "C_BaseModelEntity",
                            &SchemaClassBindingStorage<C_BaseModelEntity>::s_Binding, &g_C_BaseModelEntity_DataDescMap); // info client.dll:0x1131808
DECLARE_ENTITY_CLASS_INFO(C_BaseClientUIEntity);

EntClassInfo_t* C_BaseClientUIEntity_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<C_BaseModelEntity_ClassInfo> s_info(nullptr, "C_BaseClientUIEntity", "C_BaseClientUIEntity",
        &SchemaClassBindingStorage<C_BaseClientUIEntity>::s_Binding, &g_C_BaseClientUIEntity_DataDescMap); // client.dll:0x1131840
    return &s_info;
}

} // namespace ClientEntityClassInit
