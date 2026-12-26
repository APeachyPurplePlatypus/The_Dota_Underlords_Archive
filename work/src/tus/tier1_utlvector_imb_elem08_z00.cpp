// src: public/tier1/utlvector.h (`CUtlVector<T>::InsertMultipleBefore(int, int)`),
//      matching open 8-byte zero-initialized element specializations:
//        - server.dll:0x379ed0 (320 B, 6 chunks = 6 .pdata rows)
//        - client.dll:0x201310 (320 B, 6 chunks = 6 .pdata rows)
// Canonical recipe: area=tier1 (`14.29.30148`, `--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#include <stdint.h>
#include "source2/tier1/utlvector.h"

namespace UtlVectorImbElem08 {

// guess: 8-byte element whose default constructor zeroes the leading 32-bit field.
struct Elem08_Z00_U32 {
    uint32_t m_nVal;
    uint32_t m_nExtra;
    Elem08_Z00_U32() : m_nVal(0) {}
};
static_assert(sizeof(Elem08_Z00_U32) == 8, "Elem08_Z00_U32 size");

} // namespace UtlVectorImbElem08

template int CUtlVector<UtlVectorImbElem08::Elem08_Z00_U32>::InsertMultipleBefore(int, int);
