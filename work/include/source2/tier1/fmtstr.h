#pragma once
// tier1 CFmtStrN - shared declaration (i13b, 2026-11-28; copied from work/src/client.dll/include/w162_fmtstr.h,
// which stays in place for its recorded panorama users).
// src: public tier1/fmtstr.h (CFmtStrN / CFmtStr); server.dll:0x0a2a90, client.dll:0x090530 =
//      CFmtStrN<256>::CFmtStrN(const char*, ...) (stores the vtable, m_bQuietTruncation = false at +0x08, formats
//      into m_szBuf at +0x09 with V_vsnprintfWarn( buf, 256, false, fmt, args ), length at +0x10c);
//      client.dll:0xa9ddd0 CFmtStrN<1024>::AppendFormat.
// Append is the tier1 inline copy-to-end (shipped inline at every call site).
#include <stddef.h>
#include <stdint.h>

template <int SIZE_BUF, bool QUIET_TRUNCATION = false>
class CFmtStrN {
public:
    // public SDK default constructor (stack CFmtStr in CBaseCombatWeapon::DisplayAltFireHudHint server.dll:0x7c8360:
    // vtable store, flag + first char cleared together, length = 0)
    CFmtStrN() {
        InitQuietTruncation();
        m_szBuf[0] = 0;
        m_nLength = 0;
    }
    CFmtStrN(const char* pszFormat, ...);
    // the vtable is this ONE slot (RTTI .?AV?$CFmtStrN@$0BAA@$0A@@@, server.dll:0xc6a280 = `mov byte [rcx+8],0; ret`)
    virtual void InitQuietTruncation() { m_bQuietTruncation = QUIET_TRUNCATION; }
    const char* sprintf(const char* pszFormat, ...); // src: server.dll:0x1f0670 (N = 256)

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
