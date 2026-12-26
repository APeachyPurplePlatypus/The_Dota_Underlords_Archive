// src: RTTI .?AVC_PlayerState@@; schema class binding C_PlayerState (sizeof 0x18: deadflag, hltv, v_angle)
// client.dll:0x5bbc50 (244 B) schema class ops of the value class C_PlayerState (ops 1..6): op 1 copies the two flags
// and the view angle component by component, op 3 deletes through the virtual destructor, op 6 is the virtual
// Schema_DynamicBinding.
#include "source2/client_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualValueClassDeleteOps<C_PlayerState>(int, void*, const void*);
