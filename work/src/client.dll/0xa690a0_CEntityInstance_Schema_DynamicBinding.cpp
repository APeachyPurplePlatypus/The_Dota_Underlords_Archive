// src: RTTI - CEntityInstance vtable at client.dll:0xcade90, slot 0.
// src: schema - the token points to the 0x38-byte class's descriptor at 0x102d970.
#include "source2/entity_common.h"

#include "source2/saverestore_ops_p20.h"

extern void* g_pEntityInstanceSchemaToken; // src: client.dll:0x102d850 / server.dll:0x1117bf8

CSchemaClassBinding* CEntityInstance::Schema_DynamicBinding() {
    EnsureSchemaSystemReady();
    return ResolveSchemaBinding(g_pEntityInstanceSchemaToken);
}
