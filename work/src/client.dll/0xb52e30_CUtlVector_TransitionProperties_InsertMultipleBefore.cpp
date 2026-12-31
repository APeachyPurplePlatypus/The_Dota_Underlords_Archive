// src: disasm client.dll:0xb52e30 (320 B, 6 chained chunks); xrefs from 0xb3e832 (BSetFromString) and 0xb511ed.
//      CUtlVector<panorama::TransitionProperties_t>::InsertMultipleBefore(int elem, int num):
//      GrowVector(num) with CUtlMemory::Grow inlined (UtlMemory_CalcNewAllocationCount client.dll:0xc05c10,
//      UtlMemoryGrowRealloc client.dll:0xc05b90), ShiftElementsRight(elem, num) with memmove (client.dll:0xc32060),
//      then the default-construct loop (TransitionProperties_t is trivially constructible; the 0xff byte loop at
//      0xb52f50 is the CStyleSymbol default value of the uninitialized tail). Element size 0x40 (shl 6).
#include "source2/tier1/utlvector.h"
#include "source2/panorama/transition_properties.h"

extern "C" void* __cdecl memmove(void* dst, const void* src, size_t n); // src: client.dll:0xc32060

// Explicit instantiation: the shipped out-of-line copy of the header template body.
template int CUtlVector<panorama::TransitionProperties_t>::InsertMultipleBefore(int, int);
