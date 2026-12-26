// src: Source SDK / Rene Nyffenegger Base64Decode (verified against client.dll:0xc1c330)
#include <stdint.h>
#include <string.h>

static uint8_t s_Base64DecodeTable[128] = { 0 };

static inline bool IsBase64Char(char c) {
    if (c >= 'A' && c <= 'Z') return true;
    if (c >= 'a' && c <= 'z') return true;
    if (c >= '0' && c <= '9') return true;
    if (c == '+' || c == '/') return true;
    return false;
}

uint32_t Base64Decode(uint8_t *pDest, uint32_t nDestLen, const char *pSrc, uint32_t nSrcLen) {
    uint32_t nOut = 0;
    int i = 0;
    uint8_t char_array_4[4];
    uint8_t char_array_3[3];

    int in_ = 0;
    while (nSrcLen-- && (pSrc[in_] != '=') && IsBase64Char(pSrc[in_])) {
        char_array_4[i++ & 3] = s_Base64DecodeTable[pSrc[in_++] & 0x7f];
        if ((i & 3) == 0) {
            char_array_3[0] = (uint8_t)((char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4));
            char_array_3[1] = (uint8_t)(((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2));
            char_array_3[2] = (uint8_t)(((char_array_4[2] & 0x3) << 6) + char_array_4[3]);

            for (int j = 0; j < 3; j++) {
                if (nOut >= nDestLen) {
                    goto done_loop;
                }
                pDest[nOut++] = char_array_3[j];
            }
            if (nOut >= nDestLen) {
                break;
            }
        }
    }

done_loop:
    i &= 3;
    if (i) {
        for (size_t j = i; j < 4; j++) {
            char_array_4[j] = 0;
        }

        char_array_3[0] = (uint8_t)((char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4));
        char_array_3[1] = (uint8_t)(((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2));
        char_array_3[2] = (uint8_t)(((char_array_4[2] & 0x3) << 6) + char_array_4[3]);

        for (int j = 0; j < i - 1; j++) {
            if (nOut >= nDestLen) {
                break;
            }
            pDest[nOut++] = char_array_3[j];
        }
    }

    return nOut;
}
