// src: RTTI (?$CEntityOutputTemplate@_K at server.dll:0x0a2890; CEntityInstance at server.dll:0xb19fa0);
//      reuses work/include/source2/saverestore_ops_p20.h read-only (EnsureSchemaSystemReady server.dll:0x095180,
//      ResolveSchemaBinding server.dll:0xbd9e10).
//      Mirrors work/src/tus/saverestore_ops_p20.cpp:66-79.
// Canonical recipe: area=game/engine (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/saverestore_ops_p20.h"

extern void* g_pEntityOutputUint64SchemaToken; // src: server.dll:0x11176c0
extern void* g_pEntityInstanceSchemaToken;     // src: server.dll:0x1117bf8

// server.dll:0x0a2890 (25 B)
CSchemaClassBinding* GetEntityOutputUint64SchemaClassBinding() {
    EnsureSchemaSystemReady();
    return ResolveSchemaBinding(g_pEntityOutputUint64SchemaToken);
}

// server.dll:0xb19fa0 (25 B)
CSchemaClassBinding* GetEntityInstanceSchemaClassBinding() {
    EnsureSchemaSystemReady();
    return ResolveSchemaBinding(g_pEntityInstanceSchemaToken);
}
