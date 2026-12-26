// src: client.dll:0x30e730. The class info getter of C_GenericFlexCycler, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// C_FlexCycler has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class C_GenericFlexCycler;
class C_FlexCycler;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_C_GenericFlexCycler_DataDescMap; // src: client.dll:0x1096e38; guess: name (the class's m_DataMap)
extern datamap_t g_C_FlexCycler_DataDescMap; // src: client.dll:0x1096e70; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(C_BaseFlex);
IMPLEMENT_ENTITY_CLASS_INFO(C_FlexCycler, C_BaseFlex, nullptr, "C_FlexCycler",
                            &SchemaClassBindingStorage<C_FlexCycler>::s_Binding, &g_C_FlexCycler_DataDescMap); // info client.dll:0x1189450
DECLARE_ENTITY_CLASS_INFO(C_GenericFlexCycler);

EntClassInfo_t* C_GenericFlexCycler_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<C_FlexCycler_ClassInfo> s_info("cycler_flex", "C_GenericFlexCycler", "C_GenericFlexCycler",
        &SchemaClassBindingStorage<C_GenericFlexCycler>::s_Binding, &g_C_GenericFlexCycler_DataDescMap); // client.dll:0x11892f8
    return &s_info;
}

} // namespace ClientEntityClassInit
