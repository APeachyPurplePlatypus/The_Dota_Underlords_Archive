// src: disasm (server.dll:0x2026e0..0x20282b, 331 B, 6 CHAININFO chunks);
//      explicit instantiation of CUtlVector<EventCriteria_t>::InsertMultipleBefore(int, int).

#include <stdint.h>

#include "source2/tier1/utlvector.h"

struct EventCriteria_t {
    uint32_t m_eType;                 // +0x00
    uint32_t m_nParam = 0;            // +0x04
    CUtlVector<uint32_t> m_vecValues; // +0x08
};
static_assert(sizeof(EventCriteria_t) == 0x20, "EventCriteria_t size");

template int CUtlVector<EventCriteria_t>::InsertMultipleBefore(int, int);
