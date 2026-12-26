#pragma once
// src: RTTI (.?AVCPointClientUIDialog@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPointClientUIDialog 0x7f0 [2 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPointClientUIDialog header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

// ---- CPointClientUIDialog (schema server.dll.json: sizeof 0x7f0, 2 fields, base CBaseModelEntity 0x638) ----
class CPointClientUIDialog : public CBaseModelEntity {
public:
    uint32_t GetHierarchyTransmitFlagsImpl(); // server.dll:0x09d560 (206 B)
    void DialogClosed(CBaseEntity* pActivator); // server.dll:0x09d440 (256 B, slot 215); guess: name

    bool m_bActive;                 // +0x638
    uint8_t m_OpaqueBaseUI[0x1af];  // +0x639..+0x7e8 // RULE-EXCEPTION: filler-member, opaque CBaseClientUIEntity state before m_hActivator (+0x7e8)
    CBaseHandle m_hActivator;       // +0x7e8
    bool m_bStartEnabled;           // +0x7ec
    uint8_t m_nAlign7ed[3];         // +0x7ed..+0x7f0
};
static_assert(offsetof(CPointClientUIDialog, m_bActive) == 0x638, "Dialog::m_bActive");
static_assert(offsetof(CPointClientUIDialog, m_hActivator) == 0x7e8, "Dialog::m_hActivator");
static_assert(offsetof(CPointClientUIDialog, m_bStartEnabled) == 0x7ec, "Dialog::m_bStartEnabled");
static_assert(sizeof(CPointClientUIDialog) == 0x7f0, "CPointClientUIDialog size");
