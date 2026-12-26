// src: client.dll:0x304c80. The class info getter of C_FuncBrush, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// C_BaseModelEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class C_FuncBrush;
class C_BaseModelEntity;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_C_FuncBrush_DataDescMap; // src: client.dll:0x106bf98; guess: name (the class's m_DataMap)
extern datamap_t g_C_BaseModelEntity_DataDescMap; // src: client.dll:0x107d240; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(C_BaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseModelEntity, C_BaseEntity, "basemodelentity", "C_BaseModelEntity",
                            &SchemaClassBindingStorage<C_BaseModelEntity>::s_Binding, &g_C_BaseModelEntity_DataDescMap); // info client.dll:0x1131808
DECLARE_ENTITY_CLASS_INFO(C_FuncBrush);

EntClassInfo_t* C_FuncBrush_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<C_BaseModelEntity_ClassInfo> s_info(nullptr, "C_FuncBrush", "C_FuncBrush",
        &SchemaClassBindingStorage<C_FuncBrush>::s_Binding, &g_C_FuncBrush_DataDescMap); // client.dll:0x1187c90
    return &s_info;
}

} // namespace ClientEntityClassInit
