#pragma once
// src: RTTI (.?AVC_TintController@@, .?AVC_BaseEntity@@ in client.dll:0x810990)
//      schema (work/schemas/client.dll.json C_TintController sizeof 1264, 0 fields)
// Canonical Source 2 C_TintController header (reads client_entities.h & gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "client_entities.h"

class C_TintController : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CUtlVector<void*> m_vecTintedEntities; // +0x4d8..+0x4f0 (SDK vector: the inline constructor in the schema class ops client.dll:0x308920 zeroes count, memory and allocation count)

    ~C_TintController() override; // src: client.dll:0x810990
};
static_assert(offsetof(C_TintController, m_vecTintedEntities) == 1240, "C_TintController::m_vecTintedEntities");
static_assert(sizeof(C_TintController) == 1264, "C_TintController size");
