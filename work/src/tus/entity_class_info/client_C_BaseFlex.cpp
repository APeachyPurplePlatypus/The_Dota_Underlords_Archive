// src: client.dll:0x2fbfa0. The class info getter of C_BaseFlex, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// C_BaseAnimatingOverlay has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class C_BaseFlex;
class C_BaseAnimatingOverlay;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_C_BaseFlex_DataDescMap; // src: client.dll:0x1090670; guess: name (the class's m_DataMap)
extern datamap_t g_C_BaseAnimatingOverlay_DataDescMap; // src: client.dll:0x107d1d0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(C_BaseAnimating);
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseAnimatingOverlay, C_BaseAnimating, "baseanimating_overlay", "C_BaseAnimatingOverlay",
                            &SchemaClassBindingStorage<C_BaseAnimatingOverlay>::s_Binding, &g_C_BaseAnimatingOverlay_DataDescMap); // info client.dll:0x1183c88
DECLARE_ENTITY_CLASS_INFO(C_BaseFlex);

EntClassInfo_t* C_BaseFlex_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<C_BaseAnimatingOverlay_ClassInfo> s_info("baseflex", "C_BaseFlex", "C_BaseFlex",
        &SchemaClassBindingStorage<C_BaseFlex>::s_Binding, &g_C_BaseFlex_DataDescMap); // client.dll:0x11853e8
    return &s_info;
}

} // namespace ClientEntityClassInit
