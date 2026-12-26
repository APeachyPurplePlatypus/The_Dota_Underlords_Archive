#pragma once
// src: RTTI (.?AVCScriptItem@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CScriptItem 0x8a8 [2 fields], base CItem 0x878);
//      reads server_item_generic.h & server_entities.h read-only.
// Standalone Source 2 server CScriptItem header.

#include <stddef.h>
#include <stdint.h>

#include "server_item_generic.h"

// ---- CScriptItem (schema server.dll.json: sizeof 0x8a8, 2 fields, base CItem 0x878) ----
class CScriptItem : public CItem {
public:
    void OnPlayerPickupScript(CBaseEntity* pActivator) override;   // server.dll:0x8745e0 (81 B)
    void OnPickedUp(CBaseEntity* pUnused, CBaseEntity* pActivator) override; // slot 263, server.dll:0x874640 (80 B)

    CEntityOutput m_OnPlayerPickupScript; // +0x878
    uint64_t m_MoveTypeOverride;          // +0x8a0
};
static_assert(offsetof(CScriptItem, m_MoveTypeOverride) == 0x8a0, "CScriptItem::m_MoveTypeOverride");
static_assert(sizeof(CScriptItem) == 0x8a8, "CScriptItem size");
