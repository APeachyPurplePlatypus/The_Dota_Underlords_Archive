#pragma once
// src: public Source SDK public/tier1/checksum_crc.h;
//      verified against server.dll:0xbfc780 (CRC32_Final), 0xbfc790 (CRC32_Init), 0xbfc7a0 (CRC32_ProcessBuffer).

#include <stdint.h>

typedef uint32_t CRC32_t;

void CRC32_Init(CRC32_t* pulCRC);                                  // src: server.dll:0xbfc790
void CRC32_ProcessBuffer(CRC32_t* pulCRC, const void* p, int len); // src: server.dll:0xbfc7a0
void CRC32_Final(CRC32_t* pulCRC);                                 // src: server.dll:0xbfc780
