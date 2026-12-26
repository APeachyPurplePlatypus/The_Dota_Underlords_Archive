// Members of the string dictionaries of the DAC item schema.
// src: server.dll:0x1f30a0, 0x1feee0; client.dll:0x6abb30, 0x6b3350
// guess: the element types (only their sizes and destructors show)

#include "../../include/source2/tier1/utlhashdict.h"

template CUtlHashDict<void*>::~CUtlHashDict();
template void CUtlHashDict<CUtlVector<int> >::Table_t::Purge();
