#pragma once
// src: RTTI .?AV<Class>Alias_<classname>@@ (server.dll); schema class bindings of the same names (work/schemas/server.dll.json).
//      An aliased entity class is an empty subclass of its entity class with its own schema binding and vtables
//      (Source SDK LINK_ENTITY_TO_CLASS_ALIASED pattern); its constructor is inlined into its schema class ops
//      (census: work/notes/schema-ops-family.md).

#include "entity_common.h" // CSchemaClassBinding, Schema_DynamicBinding (slot 0)

// guess: macro name. Declares <className>Alias_<mapClassName> (the RTTI name is real).
#define DECLARE_ENTITY_CLASS_ALIAS(mapClassName, className)                     \
    class className##Alias_##mapClassName : public className {                  \
    public:                                                                     \
        CSchemaClassBinding* Schema_DynamicBinding() override; /* slot 0 */     \
    }
