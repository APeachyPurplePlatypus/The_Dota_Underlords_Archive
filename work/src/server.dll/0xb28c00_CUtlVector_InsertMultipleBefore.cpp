// src: public SDK tier1/utlvector.h CUtlVector<T>::InsertMultipleBefore(int, int, const T*)
//      (server.dll:0xb28c00, 392 B, 6-chunk; 8-byte default-zeroed element type CUtlSymbolLarge).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/gameentitysystem.h"
#include "source2/tier1/utlvector.h"

template int CUtlVector<CUtlSymbolLarge>::InsertMultipleBefore(int elem, int num, const CUtlSymbolLarge* pToInsert);
