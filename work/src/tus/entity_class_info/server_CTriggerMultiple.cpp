// src: server.dll:0x448100. The class info getter of CTriggerMultiple, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseTrigger has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CTriggerMultiple;
class CBaseTrigger;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CTriggerMultiple_DataDescMap; // src: server.dll:0x11ea308; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseTrigger_DataDescMap; // src: server.dll:0x11e1430; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseToggle);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseTrigger, CBaseToggle, "trigger", "CBaseTrigger",
                            &SchemaClassBindingStorage<CBaseTrigger>::s_Binding, &g_CBaseTrigger_DataDescMap); // info server.dll:0x12a7dd0
DECLARE_ENTITY_CLASS_INFO(CTriggerMultiple);

EntClassInfo_t* CTriggerMultiple_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseTrigger_ClassInfo> s_info("trigger_multiple", "CTriggerMultiple", "CTriggerMultiple",
        &SchemaClassBindingStorage<CTriggerMultiple>::s_Binding, &g_CTriggerMultiple_DataDescMap); // server.dll:0x12afca8
    return &s_info;
}

} // namespace ServerEntityClassInit
