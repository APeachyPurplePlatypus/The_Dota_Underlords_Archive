// src: guess - skips legacy CNavArea ApproachInfo entries in CUtlBuffer (server.dll:0xbc2a70, 491 B, 3 chained chunks)
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include <stdint.h>
#include "source2/tier1/utlbuffer.h"

inline unsigned char CUtlBuffer::GetUnsignedChar() {
    unsigned char c;
    if (!IsText()) {
        GetTypeBin(c);
    } else {
        c = (unsigned char)GetUnsignedShort();
    }
    return c;
}

inline unsigned int CUtlBuffer::GetUnsignedInt() {
    unsigned int u;
    GetType(u);
    return u;
}

// server.dll:0xbc2a70 (491 B, 3 chained chunks)
void NavSkipLegacyApproachInfo(CUtlBuffer& buf, int nVersion) {
    (void)nVersion;
    unsigned char nCount = buf.GetUnsignedChar();
    for (int i = 0; i < nCount; ++i) {
        buf.GetUnsignedInt();
        buf.GetUnsignedInt();
        buf.GetUnsignedChar();
        buf.GetUnsignedInt();
        buf.GetUnsignedChar();
    }
}
