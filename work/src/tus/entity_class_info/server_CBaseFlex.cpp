// src: server.dll:0xc6d80. The class info getter of CBaseFlex, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseAnimatingOverlay has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CBaseFlex;
class CBaseAnimatingOverlay;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CBaseFlex_DataDescMap; // src: server.dll:0x1194d40; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseAnimatingOverlay_DataDescMap; // src: server.dll:0x117cba0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseAnimating);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseAnimatingOverlay, CBaseAnimating, "baseanimating_overlay", "CBaseAnimatingOverlay",
                            &SchemaClassBindingStorage<CBaseAnimatingOverlay>::s_Binding, &g_CBaseAnimatingOverlay_DataDescMap); // info server.dll:0x1299258
DECLARE_ENTITY_CLASS_INFO(CBaseFlex);

EntClassInfo_t* CBaseFlex_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseAnimatingOverlay_ClassInfo> s_info(nullptr, "CBaseFlex", "CBaseFlex",
        &SchemaClassBindingStorage<CBaseFlex>::s_Binding, &g_CBaseFlex_DataDescMap); // server.dll:0x1299298
    return &s_info;
}

} // namespace ServerEntityClassInit
