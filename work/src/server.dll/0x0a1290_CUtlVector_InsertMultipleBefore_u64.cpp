// src: public Source SDK tier1/utlvector.h CUtlVector<T, A>::InsertMultipleBefore(int elem, int num),
//      out-of-line instantiation for 8-byte CUtlSymbolLarge (ICF-folded with 122 twins across server/client/host).
//      Caller RTTI: CUtlVectorDataOps<CNetworkUtlVectorBase<CUtlSymbolLarge,...>, 1> at server.dll:0x0a0c90, 0x71f140, 0x76f430.
//      Mirrors work/src/tus/tier1_utlvector_insertmultiplebefore.cpp (canonical game recipe).
// Canonical recipe: area=game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/tier1_containers.h"

template int CUtlVector<CUtlSymbolLarge, CUtlMemory<CUtlSymbolLarge, int> >::InsertMultipleBefore(int, int);
