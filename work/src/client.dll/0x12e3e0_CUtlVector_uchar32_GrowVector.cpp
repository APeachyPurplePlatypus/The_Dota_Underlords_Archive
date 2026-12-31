// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlvector.h` (CUtlVector<uchar32,CUtlMemory<uchar32,int> >::GrowVector), client.dll 0x12e3e0 (194 B, 5 chunks)
// MATCHED on --toolset 14.29.30148, valve profile, /Ob3 /fp:fast /Iwork/include. Instantiated from the shared tier1 header set.
// Shipped keeps CUtlVector<uchar32>::GrowVector out of line because textentry.cpp instantiates multiple callers
// (InsertBefore in InsertCharacters, AddMultipleToTail in Undo/Redo/SetText); see work/src/client.dll/0xb71200_CTextEntry_UndoRedo.cpp.
#include "source2/tier1/utlvector.h"
#include "source2/panorama_panel2d.h"

template void CUtlVector<uchar32>::GrowVector(int);
