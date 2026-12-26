// src: disasm (client.dll:0x884440, 0xa38470, 0xa38310, 0x77c8a0)
// Client CUtlVector::AddToTail append helpers (timeline events and CUtlString-bearing named records).

#include "include/client_utlvector_append_ops.h"

ClientTimelineEvent72_t* CClientTimelineEventVector::AppendEvent() {
    int32_t nIndex = AddToTail();
    return &Element(nIndex);
}

template int CUtlVector<ClientNamedItem24_t>::AddToTail(const ClientNamedItem24_t&);
template int CUtlVector<ClientNamedBitfieldItem24_t>::AddToTail(const ClientNamedBitfieldItem24_t&);
template int CUtlVector<ClientNamedRecord64_t>::AddToTail(const ClientNamedRecord64_t&);
