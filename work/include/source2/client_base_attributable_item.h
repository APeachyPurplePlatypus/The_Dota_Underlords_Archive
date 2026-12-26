#pragma once
// src: RTTI (.?AVC_BaseAttributableItem@@, .?AVC_EconEntity@@ in client.dll:0x8e0df0)
//      schema (work/schemas/client.dll.json C_BaseAttributableItem sizeof 3056, base C_EconEntity)
// Canonical Source 2 C_BaseAttributableItem header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class C_BaseAttributableItem : public C_EconEntity {
public:
    void OnDataChanged(int32_t updateType); // src: client.dll:0x8e0df0
};
static_assert(sizeof(C_BaseAttributableItem) == 3056, "C_BaseAttributableItem size");
