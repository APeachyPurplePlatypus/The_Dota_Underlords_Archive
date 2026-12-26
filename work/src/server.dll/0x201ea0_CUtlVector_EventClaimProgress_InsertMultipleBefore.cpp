// src: disasm (server.dll:0x201ea0..0x201fe6, 326 B, 6 CHAININFO chunks);
//      explicit instantiation of CUtlVector<EventClaimProgress_t>::InsertMultipleBefore(int, int).

#include "source2/dac_event_challenges.h"

template int CUtlVector<EventClaimProgress_t>::InsertMultipleBefore(int, int);
