// src: server.dll:0x9fb90. Entity class registration of CPointClientUIWorldTextPanel: the getter, which the module keeps out of line. Names and addresses are the ones it loads.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CPointClientUIWorldTextPanel;
class CPointClientUIWorldPanel;

template <> ScriptClassDesc_t* GetScriptDesc<CPointClientUIWorldPanel>(); // src: server.dll:0x9f420

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CPointClientUIWorldTextPanel_DataDescMap; // src: server.dll:0x11386f8; guess: name (the class's m_DataMap)
extern datamap_t g_CPointClientUIWorldPanel_DataDescMap; // src: server.dll:0x1139580; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseClientUIEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CPointClientUIWorldPanel, CBaseClientUIEntity, "point_clientui_world_panel", "CPointClientUIWorldPanel",
                            &SchemaClassBindingStorage<CPointClientUIWorldPanel>::s_Binding, &g_CPointClientUIWorldPanel_DataDescMap); // info server.dll:0x1298888, binding 0x11381a0
IMPLEMENT_ENTITY_CLASS_INFO(CPointClientUIWorldTextPanel, CPointClientUIWorldPanel, "point_clientui_world_text_panel", "CPointClientUIWorldTextPanel",
                            &SchemaClassBindingStorage<CPointClientUIWorldTextPanel>::s_Binding, &g_CPointClientUIWorldTextPanel_DataDescMap); // info server.dll:0x125e5a8, binding 0x1138210

DECLARE_ENTITY_CLASS(CPointClientUIWorldTextPanel);
ENTITY_CLASS_GETTER(CPointClientUIWorldTextPanel, CPointClientUIWorldPanel)

} // namespace ServerEntityClassInit
