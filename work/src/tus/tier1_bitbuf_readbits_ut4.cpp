// src: public SDK tier1/bitbuf.cpp bf_read::ReadBits; callers server.dll:0xbde8c0 (ReadBytes) and 0xbde8f0 (ReadFloat).
// The bit reader of this build is declared as CBitBufReadOps in work/include/source2/convar_bitbuf_p21.h (the name its
// recorded callers bind; the public name of the class is bf_read).
// Recipe: tier1 area (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/convar_bitbuf_p21.h"

// ---- server.dll:0xbde6b0 / client.dll:0xc08a20 (516 B) ----
void CBitBufReadOps::ReadBits(void* pOutData, int nBits)
{
    unsigned char* pOut = (unsigned char*)pOutData;
    int nBitsLeft = nBits;

    // align output to dword boundary
    while (((size_t)pOut & 3) != 0 && nBitsLeft >= 8) {
        *pOut = (unsigned char)ReadUBitLong(8);
        ++pOut;
        nBitsLeft -= 8;
    }

    // read dwords
    while (nBitsLeft >= 32) {
        *((uint32_t*)pOut) = ReadUBitLong(32);
        pOut += sizeof(uint32_t);
        nBitsLeft -= 32;
    }

    // read remaining bytes
    while (nBitsLeft >= 8) {
        *pOut = ReadUBitLong(8);
        ++pOut;
        nBitsLeft -= 8;
    }

    // read remaining bits
    if (nBitsLeft) {
        *pOut = ReadUBitLong(nBitsLeft);
    }
}
