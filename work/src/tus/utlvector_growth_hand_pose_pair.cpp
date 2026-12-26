// CUtlVector<handposepair_t>::InsertMultipleBefore.
// Element types: the RTTI names of the classes whose virtual functions call each function (or a recorded caller).
#include "source2/handposepair.h"
#include "source2/tier1/utlvector.h"

// src: server.dll:0x720cd0, client.dll:0x615dc0: RTTI CUtlVectorDataOps<CUtlVector<handposepair_t>> (server 0x71f4c0, client 0x60ded0)
template int CUtlVector<handposepair_t>::InsertMultipleBefore(int, int);
