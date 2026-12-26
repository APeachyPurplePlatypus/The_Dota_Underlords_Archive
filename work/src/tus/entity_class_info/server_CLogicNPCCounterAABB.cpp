// src: server.dll:0x87c140. The class info getter of CLogicNPCCounterAABB, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CLogicNPCCounter has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CLogicNPCCounterAABB;
class CLogicNPCCounter;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CLogicNPCCounterAABB_DataDescMap; // src: server.dll:0x11b0728; guess: name (the class's m_DataMap)
extern datamap_t g_CLogicNPCCounter_DataDescMap; // src: server.dll:0x11b1d28; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CLogicNPCCounter, CBaseEntity, "logic_npc_counter_radius", "CLogicNPCCounter",
                            &SchemaClassBindingStorage<CLogicNPCCounter>::s_Binding, &g_CLogicNPCCounter_DataDescMap); // info server.dll:0x12b6de8
DECLARE_ENTITY_CLASS_INFO(CLogicNPCCounterAABB);

EntClassInfo_t* CLogicNPCCounterAABB_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CLogicNPCCounter_ClassInfo> s_info("logic_npc_counter_aabb", "CLogicNPCCounterAABB", "CLogicNPCCounterAABB",
        &SchemaClassBindingStorage<CLogicNPCCounterAABB>::s_Binding, &g_CLogicNPCCounterAABB_DataDescMap); // server.dll:0x12b6db0
    return &s_info;
}

} // namespace ServerEntityClassInit
