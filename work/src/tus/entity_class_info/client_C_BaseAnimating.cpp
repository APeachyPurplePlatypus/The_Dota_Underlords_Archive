// src: client.dll:0x742e0. The class info getter of C_BaseAnimating, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// C_BaseModelEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class C_BaseAnimating;
class C_BaseModelEntity;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_C_BaseAnimating_DataDescMap; // src: client.dll:0x107d208; guess: name (the class's m_DataMap)
extern datamap_t g_C_BaseModelEntity_DataDescMap; // src: client.dll:0x107d240; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(C_BaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseModelEntity, C_BaseEntity, "basemodelentity", "C_BaseModelEntity",
                            &SchemaClassBindingStorage<C_BaseModelEntity>::s_Binding, &g_C_BaseModelEntity_DataDescMap); // info client.dll:0x1131808
DECLARE_ENTITY_CLASS_INFO(C_BaseAnimating);

EntClassInfo_t* C_BaseAnimating_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<C_BaseModelEntity_ClassInfo> s_info("baseanimating", "C_BaseAnimating", "C_BaseAnimating",
        &SchemaClassBindingStorage<C_BaseAnimating>::s_Binding, &g_C_BaseAnimating_DataDescMap); // client.dll:0x1131620
    return &s_info;
}

} // namespace ClientEntityClassInit
