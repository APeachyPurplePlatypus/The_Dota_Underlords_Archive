// src: disasm (server.dll:0x1f5220..0x1f535d, 317 B, 3 CHAININFO chunks);
//      explicit instantiation of CUtlHashDict<CUtlVector<CUtlString>>::~CUtlHashDict().

#include "source2/tier1/utlhashdict.h"
#include "source2/tier1/utlstring.h"

extern template void CUtlVector<CUtlHashDict<CUtlVector<CUtlString>>::Entry_t>::Purge();
extern template CUtlVector<CUtlVector<CUtlHashDict<CUtlVector<CUtlString>>::Entry_t>>::~CUtlVector();

template CUtlHashDict<CUtlVector<CUtlString>>::~CUtlHashDict();
