// src: host.dll:0x2a6f80 (Source 2 Tier1 LZSS/LZ77 block decompressor, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Decompresses a 4-byte-prefixed LZSS stream (MSB set = stored uncompressed; otherwise 16-bit flag words with 12-bit offset + 4-bit length+3).

#include <stdint.h>
#include <stddef.h>
#include <string.h>

uint32_t DecompressLZSS(const uint8_t* pIn, uint32_t nInSize, uint8_t* pOut, uint32_t nOutCapacity) {
    if (nInSize < 4) {
        return 0;
    }
    uint32_t nHeader = ((uint32_t)pIn[3] << 24) | ((uint32_t)pIn[2] << 16) | ((uint32_t)pIn[1] << 8) | pIn[0];
    uint32_t nOutSize = nHeader & 0x7FFFFFFFu;
    if (nOutCapacity < nOutSize) {
        return 0;
    }
    if ((int32_t)nHeader < 0) {
        if ((size_t)nInSize - 4 < (size_t)nOutSize) {
            return 0;
        }
        memcpy(pOut, pIn + 4, nOutSize);
        return nOutSize;
    }
    if (nInSize < 6) {
        return 0;
    }
    uint16_t nCmdByte = (uint16_t)(((uint16_t)pIn[5] << 8) | pIn[4]);
    const uint8_t* pSrc = pIn + 6;
    const uint8_t* pSrcEnd = pIn + nInSize;
    uint8_t* pDst = pOut;
    uint8_t* pDstEnd = pOut + nOutSize;
    int nCmdBits = 16;
    while (pDst < pDstEnd) {
        if (nCmdBits == 0) {
            pSrc += 2;
            if (pSrc > pSrcEnd) {
                return 0;
            }
            nCmdByte = (uint16_t)(((uint16_t)pSrc[-1] << 8) | pSrc[-2]);
            nCmdBits = 16;
        }
        if (nCmdByte & 1) {
            pSrc += 2;
            if (pSrc > pSrcEnd) {
                return 0;
            }
            uint32_t nCode = ((uint32_t)pSrc[-1] << 8) | pSrc[-2];
            uint32_t nCount = (nCode & 0xFu) + 3;
            uint32_t nOffset = (nCode >> 4) + 1;
            uint8_t* pCopy = pDst - nOffset;
            if (pCopy < pOut) {
                return 0;
            }
            if (pDst + nCount > pDstEnd) {
                return 0;
            }
            if (nOffset == 1) {
                uint8_t val = *pCopy;
                for (uint32_t i = 0; i < nCount; ++i) {
                    pDst[i] = val;
                }
                pDst += nCount;
            } else {
                for (uint32_t i = 0; i < nCount; ++i) {
                    *pDst++ = *pCopy++;
                }
            }
        } else {
            ++pSrc;
            if (pSrc > pSrcEnd) {
                return 0;
            }
            *pDst++ = pSrc[-1];
        }
        nCmdByte >>= 1;
        --nCmdBits;
    }
    return nOutSize;
}
