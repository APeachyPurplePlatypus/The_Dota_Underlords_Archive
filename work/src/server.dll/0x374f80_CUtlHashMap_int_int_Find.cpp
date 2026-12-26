// src: disasm (server.dll:0x374f80, 276 B); the unit counts of the bot (CDAC_PB_Bot2 +0x80) are looked up with it
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlhashmap.h"

template int CUtlHashMap<int, int>::Find(const int& key) const;
