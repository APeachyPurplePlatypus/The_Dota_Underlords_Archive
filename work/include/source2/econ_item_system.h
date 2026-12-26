#pragma once
// src: RTTI (.?AVCEconItemSystem@@);
//      server.dll:0x9c0bd0 / client.dll:0x9191a0 (RemoveListener, 120 B, game, zero /d2).
// Reads frozen tier1/utlvector.h (CUtlVector) read-only.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "tier1/utlvector.h"

#include "econ_item_schema.h"

class CEconItemSystem {
public:
    static CUtlVector<void*> s_Listeners;
    virtual void RemoveListener(void* pListener);

    // i13b 2026-11-28. src: public TF2 econ_item_system.h (CEconItemSystem owns the schema; GetItemSchema());
    //      every caller of the singleton accessor adds 8 to its result to reach the schema
    //      (CEconTool_StrangePart::BInitFromKV server 0x99c4c0, IEconTool::ShouldDisplayQuantity 0x9c2150).
    CEconItemSchema* GetItemSchema() { return &m_itemSchema; }

    void Init();            // server.dll:0x9c0870, public TF2 name (str "CEconItemSystem::Init")
    void ReloadWhitelist(); // server.dll:0x9c0c70, public TF2 name (reads "item_whitelist")

    CEconItemSchema m_itemSchema; // +0x08
};
static_assert(offsetof(CEconItemSystem, m_itemSchema) == 0x08, "CEconItemSystem::m_itemSchema");

// src: public TF2 econ_item_system.h ItemSystem(); server.dll:0x9c05d0, client.dll:0x918ba0 (function-local static
//      singleton). Older stand-ins for the same function: GetRecipeItemSchemaHost (dynamic_recipe_components_g12.h),
//      DACTalentCoreDetail::GetItemSchema (server_dac_talent.h). The schema accessor is a member only: several
//      recorded sources declare their own global GetItemSchema stand-in.
CEconItemSystem* ItemSystem();
