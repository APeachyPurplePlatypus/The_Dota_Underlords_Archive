#pragma once
// src: RTTI (.?AVC_DevtestHierarchy2@@, .?AVC_BaseAnimating@@ in client.dll)
//      schema (work/schemas/client.dll.json C_DevtestHierarchy2, sizeof 2200, 0 fields)
// Canonical Source 2 C_DevtestHierarchy2 header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

extern uint32_t DevtestH2_GetModelFlags(void* pModel); // src: client.dll:0xaef220

class C_DevtestHierarchy2 : public C_BaseAnimating {
public:
    void Precache(struct CEntityPrecacheContext* pContext); // vtable slot 5: client.dll:0x9818c0
    void OnPostDataChanged(uint32_t nUpdateType); // src: client.dll:0x5e62b0
};
static_assert(sizeof(C_DevtestHierarchy2) == 2200, "C_DevtestHierarchy2 size");
