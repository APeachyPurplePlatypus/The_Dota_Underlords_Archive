// src: disasm (server.dll:0x201c00..0x201d45, 325 B, 6 CHAININFO chunks);
//      explicit instantiation of CUtlVector<EventCurrencyGrant_t>::InsertMultipleBefore(int, int).

#include "source2/dac_event_challenges.h"

template int CUtlVector<EventCurrencyGrant_t>::InsertMultipleBefore(int, int);
