// src: public/tier1/bitbuf.h, tier1/bitbuf.cpp (Source SDK 2013 bodies)
//      server.dll:0xbdef00 bf_write::WriteString (395 B, 3 chunks)
#include "../../include/source2/tier1_resource_name_table.h"

void bf_write::WriteSBitLong(int data, int numbits) {
    // Force the sign-extension bit to be correct even in the case of overflow.
    int nValue = data;
    int nPreserveBits = (0x7FFFFFFF >> (32 - numbits));
    int nSignExtension = (nValue >> 31) & ~nPreserveBits;
    nValue &= nPreserveBits;
    nValue |= nSignExtension;

    WriteUBitLong(nValue, numbits);
}

void bf_write::WriteChar(int val) {
    WriteSBitLong(val, sizeof(char) << 3);
}

bool bf_write::WriteString(const char* pStr) {
    if (pStr) {
        do {
            WriteChar(*pStr);
            ++pStr;
        } while (*(pStr - 1) != 0);
    } else {
        WriteChar(0);
    }

    return !IsOverflowed();
}
