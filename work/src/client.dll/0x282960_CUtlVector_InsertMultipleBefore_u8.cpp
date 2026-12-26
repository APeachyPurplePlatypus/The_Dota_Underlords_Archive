// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlvector.h` (CUtlVector<unsigned char,CUtlMemory<unsigned char,int> >::InsertMultipleBefore), client.dll 0x282960 (94 B)
// MATCHED on --toolset 14.29.30037, no extra flags. Instantiated from the shared tier1 header set (include/source2/tier1/utlvector.h).
#include "../../include/source2/tier1/utlvector.h"

// shipped keeps CUtlVector<unsigned char>::GrowVector out of line (this member is a 94 B caller). It has several
// callers in the real image, so the sibling members are instantiated here too; the match depends on that
// (with one caller the inliner folds GrowVector into InsertMultipleBefore, 277 B).
template void CUtlVector<unsigned char>::GrowVector(int);
template int CUtlVector<unsigned char>::InsertBefore(int);
template int CUtlVector<unsigned char>::AddMultipleToTail(int);
template void CUtlVector<unsigned char>::CopyArray(const unsigned char*, int);
template int CUtlVector<unsigned char>::InsertMultipleBefore(int, int);
