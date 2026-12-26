// src: disasm (server.dll:0x1f1120..0x1f12b6, 406 B, 3 CHAININFO chunks);
//      explicit instantiation of CUtlVector<CUtlVector<int32_t>>::operator=().

#include <stdint.h>

#include "source2/tier1/utlvector.h"

extern template int CUtlVector<int32_t>::InsertMultipleBefore(int, int);
extern template int CUtlVector<CUtlVector<int32_t>>::InsertMultipleBefore(int, int);

template CUtlVector<CUtlVector<int32_t>>& CUtlVector<CUtlVector<int32_t>>::operator=(const CUtlVector<CUtlVector<int32_t>>&);
