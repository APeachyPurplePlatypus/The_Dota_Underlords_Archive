#pragma once
// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp
//      host.dll:0x2a0050..0x2a0198 (CKeyValuesErrorSpew::ReportError, 328B x3, 3 chunks);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 header: tier1/tier1_keyvalues_errorspew.h (standalone CKeyValuesErrorSpew header).

#include <stddef.h>
#include <stdint.h>

struct HKeySymbolSpew {
    uint32_t m_Value;
    HKeySymbolSpew() : m_Value(0xFFFFFFu) {}
    explicit HKeySymbolSpew(uint32_t v) : m_Value(v) {}
};
static_assert(sizeof(HKeySymbolSpew) == 4, "HKeySymbolSpew size");

#ifndef SOURCE2_TIER1_KEYVALUES_H
// src: imp:tier0.dll!KeyValuesSystem (vtable offsets verified in host.dll:0x2a0050..0x2a0198)
class IKeyValuesSystemSpew {
public:
    virtual void* AllocKeyValuesMemory() = 0;                                             // +0x00 (slot 0)
    virtual void FreeKeyValuesMemory(void* pMem) = 0;                                     // +0x08 (slot 1)
    virtual HKeySymbolSpew GetSymbolForString(const char* name, bool bCreate = true) = 0; // +0x10 (slot 2)
    virtual const char* GetStringForSymbol(HKeySymbolSpew symbol) = 0;                    // +0x18 (slot 3)
};

extern "C" {
__declspec(dllimport) IKeyValuesSystemSpew* KeyValuesSystem(); // src: imp:tier0.dll!KeyValuesSystem
}
#endif

class IKVErrorSpewSink {
public:
    virtual void SinkSlot0() = 0;
    virtual void SinkSlot1() = 0;
    virtual void SpewError(const char* pMsg) = 0; // +0x10 (slot 2)
};

// src: public/tier1/fmtstr.h (verified in host.dll:0x1b0790)
struct CKVErrorFmtStr {
    virtual void InitQuietTruncation() {}
    bool m_bQuietTruncation;     // +0x08
    char m_szFormattedText[256]; // +0x09
    int32_t m_nLength;           // +0x10c

    CKVErrorFmtStr(const char* pszFormat, ...); // src: host.dll:0x1b0790
    const char* Access() const { return m_szFormattedText; }
};
static_assert(offsetof(CKVErrorFmtStr, m_szFormattedText) == 0x09, "CKVErrorFmtStr::m_szFormattedText");
static_assert(sizeof(CKVErrorFmtStr) == 0x110, "CKVErrorFmtStr size");

class CKeyValuesErrorSpew {
public:
    HKeySymbolSpew m_aKeySymbols[64]; // +0x000..+0x100
    const char* m_pszFileName;        // +0x100
    int32_t m_nCurDepth;              // +0x108
    int32_t m_nMaxDepth;              // +0x10c
    bool m_bHasError;                 // +0x110
    void* m_pReserved118;             // +0x118
    IKVErrorSpewSink* m_pSink;        // +0x120

    void ReportError(const char* pszError); // src: host.dll:0x2a0050 (328B x3, 3 chunks)
};
static_assert(offsetof(CKeyValuesErrorSpew, m_pszFileName) == 0x100, "CKeyValuesErrorSpew::m_pszFileName");
static_assert(offsetof(CKeyValuesErrorSpew, m_pSink) == 0x120, "CKeyValuesErrorSpew::m_pSink");
