// src: RTTI (.?AVCMessageEntity@@ vtable 0xf31668 slot 9 +0x48 -> server.dll:0x890930, 322 B);
//      schema (work/schemas/server.dll.json via work/include/source2/server_message_entity.h).
// guess: Activate - registers this CMessageEntity handle in the global message entity list after calling base 0x7d06f0.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/server_message_entity.h"
#include "source2/entity_handle_parts.h"

extern CUtlVector<CHandle<CMessageEntity> > g_MessageEntities; // src: server.dll:0x1281af8

// server.dll:0x890930 (322 B)
void CMessageEntity::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);
    g_MessageEntities.AddToTail(CHandle<CMessageEntity>(HandleFromEntity(this)));
}
