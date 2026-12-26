// src: RTTI (.?AVCGameSceneNodeHandle@@), schema CGameSceneNodeHandle (sizeof 0x10, fields m_hOwner +0x08, m_name +0x0c)
// server.dll:0x43ce00 (336 B, 3 chunks): SchemaVirtualValueClassOps<CGameSceneNodeHandle>
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/reloaded_scene_node.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualValueClassOps<CGameSceneNodeHandle>(int, void*, const void*);
