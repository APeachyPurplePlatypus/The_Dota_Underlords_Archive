#pragma once
// src: str "CSceneTokenProcessor::Error:  %s in '%s' at offset %llu : line %u : char %llu" (server.dll:0xc6aea0,
//      used by server.dll:0xb142e0); Source scene-file token processor (choreoscene parser tokenizer), here a
//      plain class with no vtable: every method is called directly on the object (server.dll:0xb143f0 GetToken,
//      0x865100 CurrentToken, 0xb142d0 error-flag accessor, ctor 0xb14280 builds the "{}()':" break set).
// Layout read from GetToken (server.dll:0xb143f0) and Error (0xb142e0).
// Note: work/include/source2/tier1_kv3_helpers_p22.h declares the same object as CCommandLineTokenParser
// (same offsets, different member reading); the Error string gives the real class name.

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

// src: public/tier1/characterset.h
struct characterset_t {
    char set[256];
};

// src: public/tier1/fmtstr.h (CFmtStrN<256>; ctor server.dll:0x0a2a90 / client.dll:0x090530).
// Layout: vtable +0x00, m_bQuietTruncation +0x08, m_szBuf +0x09, m_nLength +0x10c.
template <int SIZE_BUF, bool QUIET_TRUNCATION = false>
class CFmtStrN {
public:
    CFmtStrN(const char* pszFormat, ...);
    virtual ~CFmtStrN() {}

    operator const char*() const { return m_szBuf; }
    const char* Get() const { return m_szBuf; }

    bool m_bQuietTruncation;
    char m_szBuf[SIZE_BUF];
    int m_nLength;
};
typedef CFmtStrN<256> CFmtStr;
static_assert(offsetof(CFmtStr, m_szBuf) == 0x09, "CFmtStr::m_szBuf");
static_assert(sizeof(CFmtStr) == 0x110, "CFmtStr size");

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params);
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

class CSceneTokenProcessor {
public:
    const char* CurrentToken();          // src: server.dll:0x865100
    bool GetToken(bool bCrossLine);      // src: server.dll:0xb143f0
    bool HasError() const { return m_bError; } // src: server.dll:0xb142d0
    void Error(const char* pFmt, ...);   // src: server.dll:0xb142e0

    const char* m_pBuffer;          // +0x000 current read position (public SDK name)
    const char* m_pBufferStart;     // +0x008 guess: GetToken stores m_pBuffer - m_pBufferStart as the offset
    char m_szToken[1024];           // +0x010 (public SDK name)
    size_t m_nCurrentOffset;        // +0x410 guess: printed as "at offset %llu"
    characterset_t m_BreakSet;      // +0x418 single-char tokens "{}()':" (ctor 0xb14280)
    const char* m_pszFilename;      // +0x518 guess: printed as "in '%s'"
    bool m_bError;                  // +0x520 guess: Error reports once and sets it; GetToken fails while set
};
static_assert(offsetof(CSceneTokenProcessor, m_nCurrentOffset) == 0x410, "CSceneTokenProcessor::m_nCurrentOffset");
static_assert(offsetof(CSceneTokenProcessor, m_BreakSet) == 0x418, "CSceneTokenProcessor::m_BreakSet");
static_assert(offsetof(CSceneTokenProcessor, m_pszFilename) == 0x518, "CSceneTokenProcessor::m_pszFilename");
static_assert(offsetof(CSceneTokenProcessor, m_bError) == 0x520, "CSceneTokenProcessor::m_bError");
