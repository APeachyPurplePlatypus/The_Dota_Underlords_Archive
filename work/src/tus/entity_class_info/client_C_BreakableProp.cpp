// src: client.dll:0x2fbba0. The class info getter of C_BreakableProp, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseProp has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class C_BreakableProp;
class CBaseProp;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_C_BreakableProp_DataDescMap; // src: client.dll:0x107cdd8; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseProp_DataDescMap; // src: client.dll:0x107ce10; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(C_BaseAnimating);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseProp, C_BaseAnimating, nullptr, "CBaseProp",
                            &SchemaClassBindingStorage<CBaseProp>::s_Binding, &g_CBaseProp_DataDescMap); // info client.dll:0x1185588
DECLARE_ENTITY_CLASS_INFO(C_BreakableProp);

EntClassInfo_t* C_BreakableProp_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseProp_ClassInfo> s_info(nullptr, "C_BreakableProp", "C_BreakableProp",
        &SchemaClassBindingStorage<C_BreakableProp>::s_Binding, &g_C_BreakableProp_DataDescMap); // client.dll:0x1185428
    return &s_info;
}

} // namespace ClientEntityClassInit
