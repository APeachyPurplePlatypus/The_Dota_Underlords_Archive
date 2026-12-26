// src: disasm client.dll:0x325020 (336 B, 6 chunks) & caller 0x323c95 (CUtlVector::operator=, calls CUtlString::Purge at +0x10)
//      in predictioncopy TU; CUtlVector<T>::InsertMultipleBefore(int, int) with 0x18-byte element holding CUtlString at +0x10.
#include <stdint.h>

#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

// src: guess - 24-byte prediction entry holding a CUtlString at +0x10 (ctor zeroes +0x10; dtor purges CUtlString at 0x323ce4)
struct PredictionFieldEntry_t {
    uint64_t m_nFieldKey;     // +0x00
    uint64_t m_nFieldOffset;  // +0x08
    CUtlString m_sFieldName;  // +0x10
};
static_assert(sizeof(PredictionFieldEntry_t) == 0x18, "PredictionFieldEntry_t size");

template int CUtlVector<PredictionFieldEntry_t>::InsertMultipleBefore(int elem, int num);
