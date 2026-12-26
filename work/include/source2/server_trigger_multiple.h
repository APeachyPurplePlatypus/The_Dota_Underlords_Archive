#pragma once
// src: RTTI .?AVCTriggerMultiple@@ / .?AVCTriggerOnce@@; schema (work/schemas/server.dll.json); SDK triggers.h.
// Real classes on the shared entity I/O types (entity_io.h). The older per-source spellings (CTriggerMultipleOps in
// server_engine_entity_ops.h, the private include/trigger_once_spawn.h) are not converted yet.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"
#include "entity_io.h"

// ---- CTriggerMultiple / CTriggerOnce (schema server.dll.json: sizeof 0x808, base CBaseTrigger 0x7e0) ----
// src: RTTI .?AVCTriggerMultiple@@ / .?AVCTriggerOnce@@; SDK triggers.h
class CTriggerMultiple : public CBaseTrigger {
public:
    // Names: public Source SDK triggers.h; MultiTouch and MultiWaitOver also in the data description server.dll:0x085170
    void MultiTouch(CBaseEntity* pOther);              // src: server.dll:0x973fe0
    void MultiWaitOver();                              // src: server.dll:0x835590
    void ActivateMultiTrigger(CBaseEntity* pActivator); // server.dll:0x974020

    CEntityIOOutput m_OnTrigger; // +0x7e0
};
static_assert(offsetof(CTriggerMultiple, m_OnTrigger) == 0x7e0, "CTriggerMultiple::m_OnTrigger");
static_assert(sizeof(CTriggerMultiple) == 0x808, "CTriggerMultiple size");

struct datamap_t;
class CTriggerOnce : public CTriggerMultiple {
public:
    static datamap_t m_DataMap; // src: server.dll:0x11e6bf8 (the map the recorded data description of CTriggerOnce fills; named by its entity class info)
};
static_assert(sizeof(CTriggerOnce) == 0x808, "CTriggerOnce size");

