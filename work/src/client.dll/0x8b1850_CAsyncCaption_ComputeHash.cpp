// src: guess - client.dll:0x8b1850 (166 B) CAsyncCaption case-insensitive CRC32 hash of caption token

#include <malloc.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/convar.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) char* V_strlower_fast(char* pStr);
}

typedef uint32_t CRC32_t;
void CRC32_Init(CRC32_t* pulCRC);                                  // src: client.dll:0xc20770
void CRC32_ProcessBuffer(CRC32_t* pulCRC, const void* p, int len); // src: client.dll:0xc20780
void CRC32_Final(CRC32_t* pulCRC);                                 // src: client.dll:0xc20760

class CAsyncCaption {
public:
    CRC32_t ComputeHash(const char* pchToken);
};

// client.dll:0x8b1850 (166 B)
CRC32_t CAsyncCaption::ComputeHash(const char* pchToken) {
    int len = static_cast<int>(strlen(pchToken));
    char* pLower = static_cast<char*>(stackalloc(len + 1));
    _V_strncpy(pLower, pchToken, len + 1);
    V_strlower_fast(pLower);

    CRC32_t crc;
    CRC32_Init(&crc);
    CRC32_ProcessBuffer(&crc, pLower, len);
    CRC32_Final(&crc);
    return crc;
}
