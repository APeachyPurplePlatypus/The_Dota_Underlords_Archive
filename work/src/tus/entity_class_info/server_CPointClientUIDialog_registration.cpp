// src: server.dll:0x16d0. Entity class registration of CPointClientUIDialog: the initialiser of its cache pointer, with the getter expanded in it. Names and addresses are the ones it loads.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CPointClientUIDialog;
class CBaseModelEntity;

template <> ScriptClassDesc_t* GetScriptDesc<CBaseModelEntity>(); // src: server.dll:0x42eef0

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CPointClientUIDialog_DataDescMap; // src: server.dll:0x1139758; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseClientUIEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CPointClientUIDialog, CBaseClientUIEntity, "point_clientui_dialog", "CPointClientUIDialog",
                            &SchemaClassBindingStorage<CPointClientUIDialog>::s_Binding, &g_CPointClientUIDialog_DataDescMap); // info server.dll:0x12988c8, binding 0x1138130

DECLARE_ENTITY_CLASS(CPointClientUIDialog);
IMPLEMENT_ENTITY_CLASS(CPointClientUIDialog, CBaseModelEntity);

} // namespace ServerEntityClassInit
