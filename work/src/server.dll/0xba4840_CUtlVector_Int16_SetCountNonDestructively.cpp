// src: server.dll:0xba4840 (221 B, 4 chunks), client.dll:0xaf4390 (221 B, 4 chunks);
//      called by BuildBoneRemapTables (server.dll:0xba44f0 @ 0xba451d, 0xba456a);
//      public Source SDK tier1/utlvector.h CUtlVector<T>::SetCountNonDestructively.
// Canonical tier1/modellib recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.
#include <stdint.h>

#include "source2/tier1/utlvector.h"

template void CUtlVector<int16_t>::SetCountNonDestructively(int);
