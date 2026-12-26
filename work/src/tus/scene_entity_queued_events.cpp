// C_SceneEntity::QueuedEvents_t: growth of C_SceneEntity::m_QueuedEvents and the schema class ops.
#include "source2/client_scene_entity.h"
#include "source2/schema_class_ops.h"

// src: client.dll:0x30c6b0: RTTI CSchemaUtlVectorManipulator<CUtlVector<C_SceneEntity::QueuedEvents_t>>
template int CUtlVector<C_SceneEntity::QueuedEvents_t>::InsertMultipleBefore(int, int);
// src: client.dll:0x308140: schema class C_SceneEntity::QueuedEvents_t
template void* SchemaClassBindingOps<C_SceneEntity::QueuedEvents_t>(int, void*, const void*);
