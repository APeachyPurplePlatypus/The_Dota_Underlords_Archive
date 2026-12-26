// src: disasm (server.dll:0x201d50..0x201e9b, 331 B, 6 CHAININFO chunks);
//      explicit instantiation of CUtlVector<EventChallengeGrant_t>::InsertMultipleBefore(int, int).

#include "source2/dac_event_challenges.h"

template int CUtlVector<EventChallengeGrant_t>::InsertMultipleBefore(int, int);
