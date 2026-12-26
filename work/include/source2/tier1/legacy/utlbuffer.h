#pragma once
// LEGACY COPY (i5, 2026-11-28): the pre-integration shared CUtlBuffer header, kept only for the recorded
// split utlbuffer.cpp sources listed in work/notes/legacy-header-users.md until their rows are rebound to
// work/src/tus/tier1_utlbuffer.cpp. Do not include it in new code; use ../utlbuffer.h.
// src: host.dll:0x289280 (CUtlBuffer::GetDouble), server.dll:0xb6a380/0xa55820, client.dll:0xab7250/0xa3d300
//      imp:tier0.dll!V_strtod, imp:tier0.dll!V_strtoi64, imp:tier0.dll!V_strtoui64
// Shared Source 2 tier1 CByteswap & CUtlBuffer header (public/tier1/byteswap.h, public/tier1/utlbuffer.h).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../utlmemory.h"
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../../tier0_memalloc.h"

extern "C" {
__declspec(dllimport) double V_strtod(const char* pStr, char** ppOutEnd);                   // src: imp:tier0.dll!V_strtod
__declspec(dllimport) int64_t V_strtoi64(const char* pStr, char** ppOutEnd, int nRadix);    // src: imp:tier0.dll!V_strtoi64
__declspec(dllimport) uint64_t V_strtoui64(const char* pStr, char** ppOutEnd, int nRadix);  // src: imp:tier0.dll!V_strtoui64
__declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count);            // src: imp:tier0.dll!_V_strncmp
__declspec(dllimport) void CMemAllocSystemInitialize();                                     // src: imp:tier0.dll!CMemAllocSystemInitialize
}

// src: public/tier1/utlbuffer.h (verified in host.dll:0x2a0bd0, 0x2a0d80)
class CUtlCharConversion {
public:
    virtual char FindConversion(const char* pString, int* pLength);

    char m_nEscapeChar;         // +0x08
    const char* m_pDelimiter;   // +0x10
    int m_nDelimiterLength;     // +0x18
    int m_nCount;               // +0x1C
    int m_nMaxConversionLength; // +0x20

    char GetEscapeChar() const { return m_nEscapeChar; }
    const char* GetDelimiter() const { return m_pDelimiter; }
    int GetDelimiterLength() const { return m_nDelimiterLength; }
    int MaxConversionLength() const { return m_nMaxConversionLength; }
};

inline bool UtlBuffer_IsWhitespace(unsigned char c) {
    switch (c) {
    case ' ':
    case '\t':
    case '\n':
    case '\r':
    case '\v':
    case '\f':
        return true;
    default:
        return false;
    }
}

// src: public/tier1/byteswap.h (verified in host.dll:0x289280 CUtlBuffer::GetDouble & server.dll:0xa55820 CUtlBuffer::GetFloat)
struct CByteswap {
    unsigned int m_bSwapBytes : 1; // +0x00 bit 0
    unsigned int m_bBigEndian : 1; // +0x00 bit 1

    bool IsSwappingBytes() const { return m_bSwapBytes != 0; }

    template <typename T>
    void LowLevelByteSwap(T* pOutput, const T* pInput) {
        T temp = *pOutput;
        for (int i = 0; i < sizeof(T); ++i) {
            ((uint8_t*)&temp)[i] = ((const uint8_t*)pInput)[sizeof(T) - (i + 1)];
        }
        memcpy(pOutput, &temp, sizeof(T));
    }

    template <typename T>
    void SwapBufferToTargetEndian(T* pOutput, const T* pInput = nullptr, int count = 1) {
        if (!pInput) {
            pInput = pOutput;
        }
        if (IsSwappingBytes()) {
            for (int i = 0; i < count; ++i) {
                LowLevelByteSwap(pOutput + i, pInput + i);
            }
        } else if (pInput && pOutput != pInput) {
            for (int i = 0; i < count; ++i) {
                pOutput[i] = pInput[i];
            }
        }
    }
};
static_assert(sizeof(CByteswap) == 0x04, "CByteswap size mismatch");

// src: public/tier1/utlbuffer.h (verified sizeof 0x40 across host.dll, server.dll, client.dll)
struct CUtlBuffer {
    typedef bool (CUtlBuffer::*UtlBufferOverflowFunc_t)(int nSize);

    enum BufferFlags_t {
        TEXT_BUFFER = 0x1,
        EXTERNAL_GROWABLE = 0x2,
        CONTAINS_CRLF = 0x4,
        READ_ONLY = 0x8,
        AUTO_TABS_DISABLED = 0x10
    };

    enum BufferError_t {
        PUT_OVERFLOW = 0x1,
        GET_OVERFLOW = 0x2,
        MAX_ERROR_FLAG = GET_OVERFLOW
    };

    CUtlMemory<uint8_t> m_Memory;               // +0x00
    int m_nGet;                                 // +0x10
    int m_nPut;                                 // +0x14
    uint8_t m_nError;                           // +0x18
    uint8_t m_nFlags;                           // +0x19 (bit 0 = TEXT_BUFFER)
    uint8_t m_nReserved;                        // +0x1A
    uint8_t m_nAlignmentByte;                   // +0x1B
    int m_nTab;                                 // +0x1C
    int m_nMaxPut;                              // +0x20
    int m_nOffset;                              // +0x24
    UtlBufferOverflowFunc_t m_GetOverflowFunc;  // +0x28
    UtlBufferOverflowFunc_t m_PutOverflowFunc;  // +0x30
    CByteswap m_Byteswap;                       // +0x38
    int m_nBufferFlags;                         // +0x3C

    enum SeekType_t {
        SEEK_HEAD = 0,
        SEEK_CURRENT = 1,
        SEEK_TAIL = 2
    };

    CUtlBuffer(int growSize = 0, int initSize = 0, int nFlags = 0); // src: host.dll:0x2a0290
    CUtlBuffer(const void* pBuffer, int nSize, int nFlags);         // src: host.dll:0x2a0370
    ~CUtlBuffer() {
        if ((m_Memory.m_nGrowSize & CUtlMemory<uint8_t>::EXTERNAL_FLAGS) == 0) {
            if (m_Memory.m_pMemory) {
                g_pMemAlloc->Free(m_Memory.m_pMemory);
            }
        }
    }

    bool IsText() const { return (m_nFlags & TEXT_BUFFER) != 0; }
    bool IsGrowable() const { return (m_nFlags & EXTERNAL_GROWABLE) != 0; }
    bool IsReadOnly() const { return (m_nFlags & READ_ONLY) != 0; }
    bool IsValid() const { return m_nError == 0; }
    int TellMaxPut() const { return m_nMaxPut; }
    int GetBytesRemaining() const { return m_nMaxPut - m_nGet; }
    int TellPut() const { return m_nPut; }
    int TellGet() const { return m_nGet; }
    const void* Base() const { return m_Memory.m_pMemory; }
    const void* PeekGet(int nOffset = 0) const {
        return &m_Memory[m_nGet - m_nOffset + nOffset];
    }
    void* PeekPut(int nOffset = 0) {
        return &m_Memory[m_nPut - m_nOffset + nOffset];
    }
    void Clear() {
        m_nGet = 0;
        m_nPut = 0;
        m_nError = 0;
        m_nOffset = 0;
        m_nMaxPut = -1;
        AddNullTermination();
    }

    bool GetOverflow(int nSize) { return (this->*m_GetOverflowFunc)(nSize); }
    bool PutOverflow(int nSize) { return (this->*m_PutOverflowFunc)(nSize); }
    void SetOverflowFuncs(UtlBufferOverflowFunc_t getFunc, UtlBufferOverflowFunc_t putFunc) {
        m_GetOverflowFunc = getFunc;
        m_PutOverflowFunc = putFunc;
    }
    bool OnGetOverflow(int nSize);          // src: host.dll:0x1bdf50
    bool OnPutOverflow(int nSize);          // src: host.dll:0x2a1560

    bool CheckPut(int nSize) {
        if ((m_nError & PUT_OVERFLOW) || IsReadOnly())
            return false;
        if ((m_nPut < m_nOffset) || (m_Memory.NumAllocated() < m_nPut - m_nOffset + nSize)) {
            if (!PutOverflow(nSize)) {
                m_nError |= PUT_OVERFLOW;
                return false;
            }
        }
        return true;
    }

    bool CheckGetInline(int nSize) {
        if (m_nError & GET_OVERFLOW)
            return false;
        if (TellMaxPut() < m_nGet + nSize) {
            m_nError |= GET_OVERFLOW;
            return false;
        }
        if ((m_nGet < m_nOffset) || (m_Memory.NumAllocated() < m_nGet - m_nOffset + nSize)) {
            if (!GetOverflow(nSize)) {
                m_nError |= GET_OVERFLOW;
                return false;
            }
        }
        return true;
    }

    bool CheckPeekGet(int nOffset, int nSize) {
        if (m_nError & GET_OVERFLOW)
            return false;
        bool bOk = CheckGetInline(nOffset + nSize);
        m_nError &= ~GET_OVERFLOW;
        return bOk;
    }

    void AddNullTerminationInline() {
        if (m_nPut > m_nMaxPut) {
            if (!IsReadOnly() && ((m_nError & PUT_OVERFLOW) == 0)) {
                if (CheckPut(1)) {
                    int idx = m_nPut - m_nOffset;
                    if (idx >= 0) {
                        m_Memory[idx] = 0;
                    }
                } else {
                    m_nError &= ~PUT_OVERFLOW;
                }
            }
            m_nMaxPut = m_nPut;
        }
    }

    void SeekGetInline(SeekType_t type, int offset) {
        switch (type) {
        case SEEK_HEAD:
            m_nGet = offset;
            break;
        case SEEK_CURRENT:
            m_nGet += offset;
            break;
        case SEEK_TAIL:
            m_nGet = m_nMaxPut - offset;
            break;
        }
        if (m_nGet > m_nMaxPut) {
            m_nError |= GET_OVERFLOW;
        } else {
            m_nError &= ~GET_OVERFLOW;
            if (m_nGet < m_nOffset || m_nGet >= m_nOffset + m_Memory.NumAllocated()) {
                GetOverflow(-1);
            }
        }
    }

    char GetChar();                         // src: host.dll:0x1b04b0
    void AddNullTermination();              // src: host.dll:0x2a0410
    void EnsureCapacity(int nNum);          // src: host.dll:0x2a0a60
    bool Get(void* pMem, int nSize);        // src: host.dll:0x2a0b20
    char GetDelimitedCharInternal(CUtlCharConversion* pConv); // src: host.dll:0x2a0bd0
    void GetDelimitedString(CUtlCharConversion* pConv, char* pString, int nMaxChars); // src: host.dll:0x2a0d80
    void GetStringInternal(char* pString, int maxLenInChars); // src: host.dll:0x2a0f60
    const void* PeekGet(int nMaxSize, int nOffset); // src: host.dll:0x2a1080
    int GetStringLen();                     // src: host.dll:0x2a1110 (PeekStringLength)
    bool PeekStringMatch(int nOffset, const char* pString, int nLen); // src: host.dll:0x2a12b0
    int PeekWhiteSpace(int nOffset);        // src: host.dll:0x2a1350
    void EatWhiteSpace();                   // src: host.dll:0x2a0980
    bool EatCPPComment();                   // src: host.dll:0x2a0860
    void Put(const void* pMem, int nSize);  // src: host.dll:0x2a1470
    void SeekGet(SeekType_t eType, int nOff); // src: host.dll:0x2a1690
    void SeekPut(SeekType_t eType, int nOff); // src: host.dll:0x2a16f0
    void SetBuffer(void* pBuf, int nSize, int nMaxPut, int nFlags); // src: host.dll:0x2a0490
    int32_t GetInt();                       // src: host.dll:0x289510
    uint32_t GetUnsignedInt();              // src: host.dll:0x289860

    bool CheckGet(int nSize);               // src: host.dll:0x2a0620
    bool CheckArbitraryPeekGet(int nOffset, int& nIncrement); // src: host.dll:0x2a0560

    double GetDouble();
    float GetFloat();
};
static_assert(offsetof(CUtlBuffer, m_nGet) == 0x10, "CUtlBuffer::m_nGet offset mismatch");
static_assert(offsetof(CUtlBuffer, m_nFlags) == 0x19, "CUtlBuffer::m_nFlags offset mismatch");
static_assert(offsetof(CUtlBuffer, m_nOffset) == 0x24, "CUtlBuffer::m_nOffset offset mismatch");
static_assert(offsetof(CUtlBuffer, m_Byteswap) == 0x38, "CUtlBuffer::m_Byteswap offset mismatch");
static_assert(sizeof(CUtlBuffer) == 0x40, "CUtlBuffer size mismatch");
