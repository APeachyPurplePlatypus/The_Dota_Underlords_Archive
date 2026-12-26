// src: disasm (server.dll:0x1f1900..0x1f1aa6, 422 B, 3 CHAININFO chunks);
//      explicit instantiation of CUtlVector<EventCriteria_t>::operator=().

#include <stdint.h>

#include "source2/tier1/utlvector.h"

struct EventCriteria_t {
    uint32_t m_eType;                 // +0x00
    uint32_t m_nParam;                // +0x04
    CUtlVector<uint32_t> m_vecValues; // +0x08
};
static_assert(sizeof(EventCriteria_t) == 0x20, "EventCriteria_t size");

extern template int CUtlVector<uint32_t>::InsertMultipleBefore(int, int);
extern template int CUtlVector<EventCriteria_t>::InsertMultipleBefore(int, int);

template CUtlVector<EventCriteria_t>& CUtlVector<EventCriteria_t>::operator=(const CUtlVector<EventCriteria_t>&);
