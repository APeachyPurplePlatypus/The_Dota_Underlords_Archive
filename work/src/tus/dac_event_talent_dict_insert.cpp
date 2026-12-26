// CDACEventDefinition: the dictionary at +0x380, string -> talents (item definitions); a new empty list for a name
// src: the loader of "level_talents" server.dll:0x199300 calls this on event + 0x380 and appends the same talent number that it
//      appends to m_mapUnderlordTalents (event + 0x2d0, CUtlVector<item_definition_index_t>). The dictionary is the one of
//      source2/tier1/utlhashdict.h: hash seed 0x3501a674, handles of bucket << 16 | index.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/dac_event_ids.h"
#include "source2/econ_item_tools.h"
#include "source2/tier1/utlhashdict.h"

// server.dll:0x1f33b0, client.dll:0x6abe40 (430 B); expands CUtlHash::Insert, whose bucket append is out of line:
// server.dll:0x200e10, client.dll:0x6b4210 (323 B)
template UtlHashHandle_t CUtlHashDict<CUtlVector<item_definition_index_t> >::Insert(const char*);
