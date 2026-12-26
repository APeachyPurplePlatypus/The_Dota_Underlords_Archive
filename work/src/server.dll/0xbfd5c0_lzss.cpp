// src: Source SDK tier1/lzss.cpp (CLZSS & LZSS decompression, verified against server.dll:0xbfd360/0xbfd520/0xbfd5c0 & client.dll twins)
#include <stdint.h>
#include <string.h>
#include <malloc.h>

#define LZSS_ID            0x53535a4c
#define LZSS_LOOKSHIFT     4
#define LZSS_LOOKAHEAD     (1 << LZSS_LOOKSHIFT)

class IMemAlloc {
public:
    virtual void *Alloc_Debug(size_t nSize, const char *pFileName, int nLine) = 0;
    virtual void *Alloc(size_t nSize) = 0;
    virtual void *Realloc_Debug(void *pMem, size_t nSize, const char *pFileName, int nLine) = 0;
    virtual void *Realloc(void *pMem, size_t nSize) = 0;
    virtual void Free_Debug(void *pMem, const char *pFileName, int nLine) = 0;
    virtual void Free(void *pMem) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc *g_pMemAlloc;

struct lzss_header_t {
    unsigned int id;
    unsigned int actualSize;
};

struct lzss_node_t {
    unsigned char *pData;
    lzss_node_t *pPrev;
    lzss_node_t *pNext;
    char empty[4]; // verbatim from Source SDK public/tier1/lzss.h
};
static_assert(sizeof(lzss_node_t) == 32, "lzss_node_t size");

struct lzss_list_t {
    lzss_node_t *pStart;
    lzss_node_t *pEnd;
};

class CLZSS {
public:
    unsigned int GetActualSize(const unsigned char *pInput);
    unsigned char *Compress(unsigned char *pInput, int inputLength, unsigned int *pOutputSize, bool bFast);
    unsigned char *CompressNoAlloc(unsigned char *pInput, int inputLength, unsigned char *pOutput, unsigned int *pOutputSize, bool bFast);
    unsigned int SafeUncompress(const unsigned char *pInput, unsigned char *pOutput, unsigned int unBufSize);

private:
    void BuildHash(unsigned char *pData);

    lzss_list_t *m_pHashTable;
    lzss_node_t *m_pHashData;
    int m_nWindowSize;
};

unsigned int CLZSS::GetActualSize(const unsigned char *pInput) {
    const lzss_header_t *pHeader = (const lzss_header_t *)pInput;
    if (pHeader && pHeader->id == LZSS_ID) {
        return pHeader->actualSize;
    }
    return 0;
}

unsigned int CLZSS::SafeUncompress(const unsigned char *pInput, unsigned char *pOutput, unsigned int unBufSize) {
    unsigned int totalBytes = 0;
    int cmdByte = 0;
    int getCmdByte = 0;

    unsigned int actualSize = GetActualSize(pInput);
    if (!actualSize) {
        return 0;
    }
    if (actualSize > unBufSize) {
        return 0;
    }

    pInput += sizeof(lzss_header_t);

    for (;;) {
        if (!getCmdByte) {
            cmdByte = *pInput++;
        }
        getCmdByte = (getCmdByte + 1) & 0x07;

        if (cmdByte & 0x01) {
            int position = *pInput++ << LZSS_LOOKSHIFT;
            position |= (*pInput >> LZSS_LOOKSHIFT);
            int count = (*pInput++ & 0x0F) + 1;
            if (count == 1) {
                break;
            }
            unsigned char *pSource = pOutput - position - 1;
            totalBytes += count;
            if (totalBytes > unBufSize) {
                return 0;
            }
            for (int i = 0; i < count; i++) {
                *pOutput++ = *pSource++;
            }
        } else {
            totalBytes++;
            if (totalBytes > unBufSize) {
                return 0;
            }
            *pOutput++ = *pInput++;
        }
        cmdByte >>= 1;
    }

    if (totalBytes != actualSize) {
        return 0;
    }
    return totalBytes;
}

void CLZSS::BuildHash(unsigned char *pData) {
    lzss_list_t *pList;
    lzss_node_t *pTarget;

    int targetindex = (int)(uintptr_t)pData & (m_nWindowSize - 1);
    pTarget = &m_pHashData[targetindex];
    if (pTarget->pData) {
        pList = &m_pHashTable[*pTarget->pData];
        if (pTarget->pPrev) {
            pList->pEnd = pTarget->pPrev;
            pTarget->pPrev->pNext = 0;
        } else {
            pList->pEnd = 0;
            pList->pStart = 0;
        }
    }

    pList = &m_pHashTable[*pData];
    pTarget->pData = pData;
    pTarget->pPrev = 0;
    pTarget->pNext = pList->pStart;
    if (pList->pStart) {
        pList->pStart->pPrev = pTarget;
    } else {
        pList->pEnd = pTarget;
    }
    pList->pStart = pTarget;
}

unsigned char *CLZSS::CompressNoAlloc(unsigned char *pInput, int inputLength, unsigned char *pOutputBuf, unsigned int *pOutputSize, bool bFast) {
    if (inputLength <= sizeof(lzss_header_t) + 8) {
        return NULL;
    }

    m_pHashTable = (lzss_list_t *)(((uintptr_t)_alloca(256 * sizeof(lzss_list_t) + 16) + 16) & ~(uintptr_t)15);
    memset(m_pHashTable, 0, 256 * sizeof(lzss_list_t));

    size_t nHashDataSize = m_nWindowSize * sizeof(lzss_node_t);
    m_pHashData = (lzss_node_t *)(((uintptr_t)_alloca(((nHashDataSize + 31) & ~(size_t)15)) + 16) & ~(uintptr_t)15);
    memset(m_pHashData, 0, nHashDataSize);

    lzss_header_t *pHeader = (lzss_header_t *)pOutputBuf;
    pHeader->id = LZSS_ID;
    pHeader->actualSize = inputLength;

    unsigned char *pStart = pOutputBuf + sizeof(lzss_header_t);
    unsigned char *pEnd = pOutputBuf + inputLength - sizeof(lzss_header_t) - 8;

    unsigned char *pEncodedPosition = pStart;
    unsigned char *pLookAhead = pInput;
    unsigned char *pEncodedInserted = NULL;

    unsigned char *pCmdByte = NULL;
    int putCmdByte = 0;

    while (inputLength > 0) {
        if (!putCmdByte) {
            pCmdByte = pEncodedPosition++;
            *pCmdByte = 0;
        }
        putCmdByte = (putCmdByte + 1) & 0x07;

        int encodedLength = 0;
        int lookAheadLength = inputLength < LZSS_LOOKAHEAD ? inputLength : LZSS_LOOKAHEAD;

        lzss_node_t *pHash = m_pHashTable[pLookAhead[0]].pStart;
        int searchCount = bFast ? 8 : 0x7fffffff;
        while (pHash != NULL && searchCount-- > 0) {
            int matchLength = 0;
            int length = lookAheadLength;
            while (length-- && pHash->pData[matchLength] == pLookAhead[matchLength]) {
                matchLength++;
            }
            if (matchLength > encodedLength) {
                encodedLength = matchLength;
                pEncodedInserted = pHash->pData;
            }
            if (matchLength == lookAheadLength) {
                break;
            }
            pHash = pHash->pNext;
        }

        if (encodedLength >= 3) {
            *pCmdByte = (*pCmdByte >> 1) | 0x80;
            *pEncodedPosition++ = (unsigned char)((pLookAhead - pEncodedInserted - 1) >> LZSS_LOOKSHIFT);
            *pEncodedPosition++ = (unsigned char)(((pLookAhead - pEncodedInserted - 1) << LZSS_LOOKSHIFT) | (encodedLength - 1));
        } else {
            encodedLength = 1;
            *pCmdByte = (*pCmdByte >> 1);
            *pEncodedPosition++ = *pLookAhead;
        }

        for (int i = 0; i < encodedLength; i++) {
            BuildHash(pLookAhead++);
        }

        inputLength -= encodedLength;

        if (pEncodedPosition >= pEnd) {
            return NULL;
        }
    }

    if (inputLength != 0) {
        return NULL;
    }

    if (!putCmdByte) {
        pCmdByte = pEncodedPosition++;
        *pCmdByte = 0x01;
    } else {
        *pCmdByte = ((*pCmdByte >> 1) | 0x80) >> (7 - putCmdByte);
    }

    *pEncodedPosition++ = 0;
    *pEncodedPosition++ = 0;

    if (pOutputSize) {
        *pOutputSize = (unsigned int)(pEncodedPosition - pOutputBuf);
    }

    return pOutputBuf;
}

unsigned char *CLZSS::Compress(unsigned char *pInput, int inputLength, unsigned int *pOutputSize, bool bFast) {
    unsigned char *pStart = (unsigned char *)g_pMemAlloc->Alloc(inputLength);
    unsigned char *pFinal = CompressNoAlloc(pInput, inputLength, pStart, pOutputSize, bFast);
    if (!pFinal) {
        g_pMemAlloc->Free(pStart);
        return NULL;
    }
    return pStart;
}
