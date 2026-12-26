#pragma once
// src: public/tier1/fmtstr.h (CFmtStrN; client.dll:0x090530 is CFmtStrN<256>::CFmtStrN(const char*, ...),
//      client.dll:0xa9ddd0 CFmtStrN<1024>::AppendFormat). Layout: vtable +0x00, m_bQuietTruncation +0x08,
//      m_szBuf +0x09, m_nLength after the buffer (+0x10c for 256, +0x40c for 1024).
// Append is the tier1 inline strcpy-to-end (shipped inline at every call site).

#include <stddef.h>
#include <stdint.h>

template <int SIZE_BUF, bool QUIET_TRUNCATION = false>
class CFmtStrN {
public:
    CFmtStrN(const char* pszFormat, ...);
    virtual ~CFmtStrN() {}

    operator const char*() const { return m_szBuf; }
    const char* Get() const { return m_szBuf; }
    const char* Access() const { return m_szBuf; }
    int Length() const { return m_nLength; }

    void AppendFormat(const char* pchFormat, ...);

    void Append(const char* pchValue) {
        char* pDest = m_szBuf + m_nLength;
        const int maxLen = SIZE_BUF - m_nLength;
        char* pLast = pDest + maxLen - 1;
        while ((pDest < pLast) && (*pchValue != 0)) {
            *pDest = *pchValue;
            ++pDest;
            ++pchValue;
        }
        *pDest = 0;
        m_nLength = pDest - m_szBuf;
    }

    bool m_bQuietTruncation;
    char m_szBuf[SIZE_BUF];
    int m_nLength;
};

typedef CFmtStrN<256> CFmtStr;
typedef CFmtStrN<1024> CFmtStr1024;
static_assert(offsetof(CFmtStr, m_szBuf) == 0x09, "CFmtStr::m_szBuf");
static_assert(offsetof(CFmtStr, m_nLength) == 0x10c, "CFmtStr::m_nLength");
static_assert(offsetof(CFmtStr1024, m_nLength) == 0x40c, "CFmtStr1024::m_nLength");
