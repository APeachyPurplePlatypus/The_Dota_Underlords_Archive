// src: RTTI (.?AVCSaveRestoreFileData@@ in server.dll / client.dll);
//      public Source 2 tier1/utldict.h (CUtlDict<CUtlVector<unsigned char>*, int>::PurgeAndDeleteElements);
//      server.dll:0x76c150 (414 B) and client.dll:0x71e110 (414 B) twin.
#define SOURCE2_NO_GLOBAL_DELETE

#include "source2/saverestore_file_data.h"

// src: server.dll:0x1f9ec0 / client.dll twin (out-of-line CUtlRBTree::Purge)
template <>
void CUtlDict<CUtlVector<unsigned char>*, int>::DictElementMap_t::CTree::Purge();

// server.dll:0x76c150 / client.dll:0x71e110 (414 B, 3 chunks)
template void CUtlDict<CUtlVector<unsigned char>*, int>::PurgeAndDeleteElements();
