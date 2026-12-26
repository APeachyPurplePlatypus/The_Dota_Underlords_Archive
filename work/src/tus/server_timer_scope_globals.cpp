// src: server.dll:0x3cd60, dynamic initialiser of the global vector at 0x11effb0. The constructor's other stores are in
//      the image (m_nAllocationCount 8, grow flags 0x80000000); only the check of the alignment and the address of the
//      fixed memory are left to run time. Area game.
#include "source2/tier1/utlvector.h"

// guess: name. 0x1aba90 and 0x1b7de0 read the time stamp counter and append a zero to this vector: one cycle count of
// the nested scopes for each open timing scope.
CUtlVectorFixedGrowable<uint64_t, 8> g_TimerScopeChildCycles; // server.dll:0x11effb0
