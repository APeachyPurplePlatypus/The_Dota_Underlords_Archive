// src: server.dll:0x44dcf0. The class info getter of CFlexExpresserShim, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CFlexCycler has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CFlexExpresserShim;
class CFlexCycler;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CFlexExpresserShim_DataDescMap; // src: server.dll:0x1172ad8; guess: name (the class's m_DataMap)
extern datamap_t g_CFlexCycler_DataDescMap; // src: server.dll:0x119f4e8; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseFlex);
IMPLEMENT_ENTITY_CLASS_INFO(CFlexCycler, CBaseFlex, nullptr, "CFlexCycler",
                            &SchemaClassBindingStorage<CFlexCycler>::s_Binding, &g_CFlexCycler_DataDescMap); // info server.dll:0x12ab908
DECLARE_ENTITY_CLASS_INFO(CFlexExpresserShim);

EntClassInfo_t* CFlexExpresserShim_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CFlexCycler_ClassInfo> s_info(nullptr, "CFlexExpresserShim", "CFlexExpresserShim",
        &SchemaClassBindingStorage<CFlexExpresserShim>::s_Binding, &g_CFlexExpresserShim_DataDescMap); // server.dll:0x12b13d8
    return &s_info;
}

} // namespace ServerEntityClassInit
