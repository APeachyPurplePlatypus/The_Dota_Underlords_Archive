// src: FUN_090530 (generated: CFmtStrN-style formatting constructor, N=256)
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
extern "C" __declspec(dllimport) int V_vsnprintfWarnTrunc(char* pDest, int nDestLen, int bQuiet, const char* pFormat, va_list params);
template <int SIZE, bool bQuietWarn> class CFmtStrN {
public:
    CFmtStrN(const char* pszFormat, ...);
    virtual ~CFmtStrN();
    bool m_bQuietTruncation;
    char unk9[SIZE];
    int m_nLength;
};
static_assert(__builtin_offsetof(CFmtStrN<256, false>, m_nLength) == 0x10c, "layout");
template <int SIZE, bool bQuietWarn> CFmtStrN<SIZE, bQuietWarn>::CFmtStrN(const char* pszFormat, ...) : m_bQuietTruncation(bQuietWarn) {
    va_list args;
    va_start(args, pszFormat);
    m_nLength = V_vsnprintfWarnTrunc(unk9, SIZE, m_bQuietTruncation, pszFormat, args);
    va_end(args);
}

template class CFmtStrN<256, false>;
