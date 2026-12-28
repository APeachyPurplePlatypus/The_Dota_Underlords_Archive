#pragma once
// src: the name in RTTI .?AV?$CUtlVector@USNotificationSubtype@@V?$CUtlMemory@USNotificationSubtype@@H@@@@ (second argument of the
//      event "DACNotificationChanged", client.dll:0x1352d0); 8 bytes by the copy client.dll:0x18a2a0 and the search 0x19e78b.
// guess: member names
#include <stdint.h>

struct SNotificationSubtype {
    uint32_t m_nItemDefIndex; // +0x00 0 or an item definition (client.dll:0x19e733, 0x19e752)
    uint32_t m_nUnk4;         // +0x04 not read yet
};
static_assert(sizeof(SNotificationSubtype) == 0x08, "SNotificationSubtype size");
