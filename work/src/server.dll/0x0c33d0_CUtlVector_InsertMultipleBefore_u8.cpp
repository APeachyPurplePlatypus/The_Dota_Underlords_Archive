// src: public Source SDK tier1/utlvector.h CUtlVector<T, A>::InsertMultipleBefore(int elem, int num),
//      out-of-line instantiation for a 1-byte zero-initialized element (server.dll:0x0c33d0, called by
//      KV3 deserialization helper server.dll:0x0c42a0).
//      Mirrors work/src/tus/tier1_utlvector_insertmultiplebefore.cpp (canonical game recipe).
// Canonical recipe: area=game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/tier1_containers.h"

// src: guess - 1-byte zero-initialized element type for KV3 array loader server.dll:0x0c42a0
struct CKV3ZeroInitByte {
    uint8_t m_value;
    CKV3ZeroInitByte() : m_value(0) {}
};
static_assert(sizeof(CKV3ZeroInitByte) == 1, "CKV3ZeroInitByte size");

template int CUtlVector<CKV3ZeroInitByte, CUtlMemory<CKV3ZeroInitByte, int> >::InsertMultipleBefore(int, int);
