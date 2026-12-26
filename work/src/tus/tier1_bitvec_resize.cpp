// src: public tier1 bitvec.h CVarBitVecBase<BITCOUNTTYPE>::Resize(int resizeNumBits, bool bClearAll); the body is the
//      shared header's (work/include/source2/tier1/utlhashmaplarge_inorder.h); nothing is re-typed here.
// server.dll:0xc6910 / client.dll:0xbc370 (452 B): CVarBitVecBase<int>::Resize, the bit vector of the migrated-bucket
// bits of CUtlHashMapLarge (CLargeVarBitVec = CBitVecT<CVarBitVecBase<int>>; 85 callers in server.dll, all with a
// map + 0x18 `this`: e.g. server.dll:0x2d87bf `lea rcx,[rbx+0x18]; xor r8d,r8d; xor edx,edx; call 0xc6910`).
// Both counts are read as 32-bit ints (`movsxd rax,[rcx+4]`), hence BITCOUNTTYPE = int.
// host.dll:0x1db910 is the same function with bClearAll folded to false by the link (443 B): not built here.
// Recipe: game area, 14.29.30148, /Ob3 /fp:fast.

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlhashmaplarge_inorder.h"

template void CVarBitVecBase<int>::Resize(int, bool); // server.dll:0xc6910, client.dll:0xbc370
