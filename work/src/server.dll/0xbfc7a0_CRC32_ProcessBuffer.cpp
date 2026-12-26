// src: Source SDK tier1/checksum_crc.cpp (verified against server.dll:0xbfc7a0)
#include <stdint.h>

typedef uint32_t CRC32_t;

extern "C" __declspec(dllimport) const uint32_t g_Tier1_CRC32Table[256];

void CRC32_ProcessBuffer(CRC32_t *pulCRC, const void *pBuffer, int nBuffer) {
    CRC32_t ulCrc = *pulCRC;
    const uint8_t *pb = (const uint8_t *)pBuffer;
    unsigned int nFront;
    int nMain;
    const uint32_t *pulTable = g_Tier1_CRC32Table;

JustAfew:
    switch (nBuffer) {
    case 7:
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc ^ *pb++];
    case 6:
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc ^ *pb++];
    case 5:
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc ^ *pb++];
    case 4:
        ulCrc ^= *(const uint32_t *)pb;
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        *pulCRC = ulCrc;
        return;
    case 3:
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc ^ *pb++];
    case 2:
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc ^ *pb++];
    case 1:
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc ^ *pb++];
    case 0:
        *pulCRC = ulCrc;
        return;
    default:
        break;
    }

    nFront = ((uintptr_t)pb) & 3;
    switch (nFront) {
    case 1:
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc ^ *pb++];
    case 2:
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc ^ *pb++];
    case 3:
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc ^ *pb++];
        nBuffer -= (4 - nFront);
        break;
    }

    nMain = nBuffer >> 3;
    while (nMain--) {
        ulCrc ^= *(const uint32_t *)pb;
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        ulCrc ^= *(const uint32_t *)(pb + 4);
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        ulCrc = (ulCrc >> 8) ^ pulTable[(uint8_t)ulCrc];
        pb += 8;
    }

    nBuffer &= 7;
    goto JustAfew;
}
