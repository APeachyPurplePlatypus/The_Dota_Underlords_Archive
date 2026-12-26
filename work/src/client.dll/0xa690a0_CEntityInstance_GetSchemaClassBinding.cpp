// src: RTTI (.?AVCEntityInstance@@ in client.dll:0xa690a0, 25 B)
// Reuses SchemaBinding_EnsureInit (0x074100) and SchemaBinding_Lookup (0xbf59d0) from client_systems_factory_ops.h.

#include "source2/client_systems_factory_ops.h"

extern void* g_pEntityInstanceSchemaScope; // src: client.dll:0x102d850

class CEntityInstanceSchemaOps {
public:
    void* GetSchemaClassBinding(); // src: client.dll:0xa690a0 (25 B)
};

// src: RTTI (.?AVCEntityInstance@@, client.dll:0xa690a0; identical pattern to client.dll:0x286460)
void* CEntityInstanceSchemaOps::GetSchemaClassBinding() {
    SchemaBinding_EnsureInit();
    return SchemaBinding_Lookup(g_pEntityInstanceSchemaScope);
}
