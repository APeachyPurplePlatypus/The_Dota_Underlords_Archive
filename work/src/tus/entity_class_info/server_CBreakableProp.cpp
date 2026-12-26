// src: server.dll:0x431070. The class info getter of CBreakableProp, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseProp has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CBreakableProp;
class CBaseProp;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CBreakableProp_DataDescMap; // src: server.dll:0x117c778; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseProp_DataDescMap; // src: server.dll:0x117c7b0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseAnimating);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseProp, CBaseAnimating, nullptr, "CBaseProp",
                            &SchemaClassBindingStorage<CBaseProp>::s_Binding, &g_CBaseProp_DataDescMap); // info server.dll:0x12a9dc8
DECLARE_ENTITY_CLASS_INFO(CBreakableProp);

EntClassInfo_t* CBreakableProp_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseProp_ClassInfo> s_info(nullptr, "CBreakableProp", "CBreakableProp",
        &SchemaClassBindingStorage<CBreakableProp>::s_Binding, &g_CBreakableProp_DataDescMap); // server.dll:0x12a9b48
    return &s_info;
}

} // namespace ServerEntityClassInit
