// src: client.dll:0x3131b0. The class info getter of CInfoDynamicShadowHint, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// C_PointEntity has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CInfoDynamicShadowHint;
class C_PointEntity;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CInfoDynamicShadowHint_DataDescMap; // src: client.dll:0x1053550; guess: name (the class's m_DataMap)
extern datamap_t g_C_PointEntity_DataDescMap; // src: client.dll:0x105a000; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(C_BaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(C_PointEntity, C_BaseEntity, nullptr, "C_PointEntity",
                            &SchemaClassBindingStorage<C_PointEntity>::s_Binding, &g_C_PointEntity_DataDescMap); // info client.dll:0x11822d8
DECLARE_ENTITY_CLASS_INFO(CInfoDynamicShadowHint);

EntClassInfo_t* CInfoDynamicShadowHint_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<C_PointEntity_ClassInfo> s_info("info_dynamic_shadow_hint", "CInfoDynamicShadowHint", "CInfoDynamicShadowHint",
        &SchemaClassBindingStorage<CInfoDynamicShadowHint>::s_Binding, &g_CInfoDynamicShadowHint_DataDescMap); // client.dll:0x1189f10
    return &s_info;
}

} // namespace ClientEntityClassInit
