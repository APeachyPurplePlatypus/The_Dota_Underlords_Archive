// src: server.dll:0x743a0. Entity class registration of CLogicAutosave: the initialiser of its cache pointer, with the getter expanded in it. Names and addresses are the ones it loads.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CLogicAutosave;
class CBaseEntity;

template <> ScriptClassDesc_t* GetScriptDesc<CBaseEntity>(); // src: server.dll:0x427f00

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CLogicAutosave_DataDescMap; // src: server.dll:0x11ab618; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CLogicalEntity); // getter server.dll:0x3d5cb0
IMPLEMENT_ENTITY_CLASS_INFO(CLogicAutosave, CLogicalEntity, "logic_autosave", "CLogicAutosave",
                            &SchemaClassBindingStorage<CLogicAutosave>::s_Binding, &g_CLogicAutosave_DataDescMap); // info server.dll:0x12b68d0, binding 0x11a7d40

DECLARE_ENTITY_CLASS(CLogicAutosave);
IMPLEMENT_ENTITY_CLASS(CLogicAutosave, CBaseEntity);

} // namespace ServerEntityClassInit
