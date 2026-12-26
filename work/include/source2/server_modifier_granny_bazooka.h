#pragma once
// src: RTTI (.?AVCDAC_Modifier_Granny_Lizard_Bazooka@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x16b690);
//      reads server_abilities.h & server_entities.h read-only.
// Standalone Source 2 server CDAC_Modifier_Granny_Lizard_Bazooka game header.

#include <stddef.h>
#include <stdint.h>

#include "server_abilities.h"

struct CGrannyKillEvent {
    uint8_t m_Opaque00[0xa0]; // +0x00..+0xa0 // RULE-EXCEPTION: filler-member, opaque combat kill event prefix before m_hUnit (+0xa0)
    CBaseHandle m_hUnit;      // +0xa0
};
static_assert(offsetof(CGrannyKillEvent, m_hUnit) == 0xa0, "CGrannyKillEvent::m_hUnit");

struct CGrannyEventResult {
    uint64_t m_nStatus; // +0x00
    uint32_t m_nLo;     // +0x08
    uint32_t m_nHi;     // +0x0c
};
static_assert(sizeof(CGrannyEventResult) == 0x10, "CGrannyEventResult size");

// ---- CDAC_Modifier_Granny_Lizard_Bazooka (server.dll game modifier) ----
class CDAC_Modifier_Granny_Lizard_Bazooka {
public:
    virtual ~CDAC_Modifier_Granny_Lizard_Bazooka();

    CGrannyEventResult OnUnitKilled(const CGrannyKillEvent* pEvt); // server.dll:0x16b690 (205 B)

    uint8_t m_OpaqueBase08[0x50]; // +0x008..+0x058 // RULE-EXCEPTION: filler-member, opaque CDAC_Modifier base prefix before m_hCaster (+0x58)
    CBaseHandle m_hCaster;        // +0x058
    CBaseHandle m_hAbility;       // +0x05c
    CBaseHandle m_hParent;        // +0x060
};
static_assert(offsetof(CDAC_Modifier_Granny_Lizard_Bazooka, m_hParent) == 0x60, "Granny::m_hParent");
