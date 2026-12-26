// src: client.dll:0x61c3a0. The class info getter of C_EconWearable, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// C_EconEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class C_EconWearable;
class C_EconEntity;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_C_EconWearable_DataDescMap; // src: client.dll:0x10a5230; guess: name (the class's m_DataMap)
extern datamap_t g_C_EconEntity_DataDescMap; // src: client.dll:0x10a4840; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(C_BaseFlex);
IMPLEMENT_ENTITY_CLASS_INFO(C_EconEntity, C_BaseFlex, nullptr, "C_EconEntity",
                            &SchemaClassBindingStorage<C_EconEntity>::s_Binding, &g_C_EconEntity_DataDescMap); // info client.dll:0x118cfb8
DECLARE_ENTITY_CLASS_INFO(C_EconWearable);

EntClassInfo_t* C_EconWearable_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<C_EconEntity_ClassInfo> s_info("wearable_item", "C_EconWearable", "C_EconWearable",
        &SchemaClassBindingStorage<C_EconWearable>::s_Binding, &g_C_EconWearable_DataDescMap); // client.dll:0x118cff8
    return &s_info;
}

} // namespace ClientEntityClassInit
