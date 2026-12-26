// src: str "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/" (client.dll:0xaa0650, 816 B):
//      base64 encoder with an optional line break inserted every 18 groups (72 output chars). A NULL output buffer
//      returns the required size (terminating null + 4 chars per 3-byte group + line breaks); an undersized buffer
//      writes an empty string, reports the required size and returns false. Real name unknown (no string names it).
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).
#include <stdint.h>
#include <string.h>
#include <limits.h>

static const char s_rgchBase64EncodingTable[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"; // src: client.dll:0xe5e8e0
static const int k_nBase64LineBreakEveryNGroups = 18; // src: client.dll:0xaa0744 (mov eax,0x12)

// Size of the encoded text for cubData input bytes, including the terminating null.
static inline uint32_t Base64EncodedSize(uint32_t cubData, const char* pszLineBreak) {
    uint32_t nGroups = (cubData + 2) / 3;
    uint32_t cchLineBreaks = pszLineBreak ? (uint32_t)strlen(pszLineBreak) * (1 + (nGroups - 1) / k_nBase64LineBreakEveryNGroups) : 0;
    return 1 + nGroups * 4 + cchLineBreaks;
}

bool FUN_aa0650(const uint8_t* pubData, uint32_t cubData, char* pchEncodedData, uint32_t* pcchEncodedData, const char* pszLineBreak) { // src: client.dll:0xaa0650
    if (pchEncodedData == nullptr) {
        *pcchEncodedData = Base64EncodedSize(cubData, pszLineBreak);
        return true;
    }

    const uint8_t* pubDataEnd = pubData + cubData;
    char* pchEncodedDataStart = pchEncodedData;
    uint32_t unLineBreakLen = pszLineBreak ? (uint32_t)strlen(pszLineBreak) : 0;
    uint32_t cchEncodedDataMax = *pcchEncodedData;
    int nNextLineBreak = unLineBreakLen ? k_nBase64LineBreakEveryNGroups : INT_MAX;

    if (cchEncodedDataMax == 0) {
        goto out_of_space;
    }
    cchEncodedDataMax--; // room for the terminating null

    while (pubDataEnd - pubData >= 3) {
        if (cchEncodedDataMax < 4 + unLineBreakLen) {
            goto out_of_space;
        }
        if (nNextLineBreak == 0) {
            memcpy(pchEncodedData, pszLineBreak, unLineBreakLen);
            pchEncodedData += unLineBreakLen;
            cchEncodedDataMax -= unLineBreakLen;
            nNextLineBreak = k_nBase64LineBreakEveryNGroups;
        }

        uint32_t un24BitsData;
        un24BitsData = (uint32_t)pubData[0] << 16;
        un24BitsData |= (uint32_t)pubData[1] << 8;
        un24BitsData |= (uint32_t)pubData[2];
        pubData += 3;

        pchEncodedData[0] = s_rgchBase64EncodingTable[(un24BitsData >> 18) & 63];
        pchEncodedData[1] = s_rgchBase64EncodingTable[(un24BitsData >> 12) & 63];
        pchEncodedData[2] = s_rgchBase64EncodingTable[(un24BitsData >> 6) & 63];
        pchEncodedData[3] = s_rgchBase64EncodingTable[un24BitsData & 63];
        pchEncodedData += 4;
        cchEncodedDataMax -= 4;
        --nNextLineBreak;
    }

    // remaining 1 or 2 input bytes, output padded with '='
    if (pubData != pubDataEnd) {
        if (cchEncodedDataMax < 4 + unLineBreakLen) {
            goto out_of_space;
        }
        if (nNextLineBreak == 0) {
            memcpy(pchEncodedData, pszLineBreak, unLineBreakLen);
            pchEncodedData += unLineBreakLen;
            cchEncodedDataMax -= unLineBreakLen;
        }

        uint32_t un24BitsData;
        un24BitsData = (uint32_t)pubData[0] << 16;
        if (pubData + 1 != pubDataEnd) {
            un24BitsData |= (uint32_t)pubData[1] << 8;
        }
        pchEncodedData[0] = s_rgchBase64EncodingTable[(un24BitsData >> 18) & 63];
        pchEncodedData[1] = s_rgchBase64EncodingTable[(un24BitsData >> 12) & 63];
        pchEncodedData[2] = pubData + 1 != pubDataEnd ? s_rgchBase64EncodingTable[(un24BitsData >> 6) & 63] : '=';
        pchEncodedData[3] = '=';
        pchEncodedData += 4;
        cchEncodedDataMax -= 4;
    }

    if (unLineBreakLen) {
        if (cchEncodedDataMax < unLineBreakLen) {
            goto out_of_space;
        }
        memcpy(pchEncodedData, pszLineBreak, unLineBreakLen);
        pchEncodedData += unLineBreakLen;
        cchEncodedDataMax -= unLineBreakLen;
    }

    *pchEncodedData = 0;
    *pcchEncodedData = (uint32_t)(pchEncodedData - pchEncodedDataStart);
    return true;

out_of_space:
    *pchEncodedData = 0;
    *pcchEncodedData = Base64EncodedSize(cubData, pszLineBreak);
    return false;
}
