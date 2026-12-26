// src: RTTI .?AVGameFileWeaponInfo_t@@ (server.dll:0xef9c20, client.dll:0xe5fd00);
//      public Source SDK tier1/utlrbtree.h CUtlRBTree<CUtlMap<int32_t, CUtlString>::Node_t, uint16_t>::Purge().
// Targets: server.dll:0x7a8c80 & client.dll:0x7a1b60 (266 B, 3 chunks each) + identical 24B-node CUtlString value RBTree::Purge twins.
// Canonical recipe: area=game (14.29.30148, --profile valve, /Ob3 /fp:fast /d2OptimizeMagicStatics- /Iwork/include).

#include <stddef.h>
#include <stdint.h>
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlmap.h"

template void CUtlRBTree<
    CUtlMap<int32_t, CUtlString>::Node_t,
    uint16_t,
    CUtlMap<int32_t, CUtlString>::CKeyLess>::Purge();
