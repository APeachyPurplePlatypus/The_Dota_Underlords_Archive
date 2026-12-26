// src: disasm (server.dll:0x202830..0x2029a8, 376 B, 6 CHAININFO chunks);
//      explicit instantiation of CUtlVector<EventCriteriaSet_t>::InsertMultipleBefore(int, int).

#include "source2/dac_event_challenges.h"

template int CUtlVector<EventCriteriaSet_t>::InsertMultipleBefore(int, int);
