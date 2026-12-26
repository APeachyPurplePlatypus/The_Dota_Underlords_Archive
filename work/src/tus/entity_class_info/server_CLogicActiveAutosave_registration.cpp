// src: server.dll:0x886ac0. Entity class registration of CLogicActiveAutosave: the getter, which the module keeps out of line. Names and addresses are the ones it loads.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CLogicActiveAutosave;
class CLogicAutosave;
class CBaseEntity;

template <> ScriptClassDesc_t* GetScriptDesc<CBaseEntity>(); // src: server.dll:0x427f00

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CLogicActiveAutosave_DataDescMap; // src: server.dll:0x11aae58; guess: name (the class's m_DataMap)
extern datamap_t g_CLogicAutosave_DataDescMap; // src: server.dll:0x11ab618; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CLogicalEntity); // getter server.dll:0x3d5cb0
IMPLEMENT_ENTITY_CLASS_INFO(CLogicAutosave, CLogicalEntity, "logic_autosave", "CLogicAutosave",
                            &SchemaClassBindingStorage<CLogicAutosave>::s_Binding, &g_CLogicAutosave_DataDescMap); // info server.dll:0x12b68d0, binding 0x11a7d40
IMPLEMENT_ENTITY_CLASS_INFO(CLogicActiveAutosave, CLogicAutosave, "logic_active_autosave", "CLogicActiveAutosave",
                            &SchemaClassBindingStorage<CLogicActiveAutosave>::s_Binding, &g_CLogicActiveAutosave_DataDescMap); // info server.dll:0x12b6908, binding 0x11a7db0

DECLARE_ENTITY_CLASS(CLogicActiveAutosave);
ENTITY_CLASS_GETTER(CLogicActiveAutosave, CBaseEntity)

} // namespace ServerEntityClassInit
