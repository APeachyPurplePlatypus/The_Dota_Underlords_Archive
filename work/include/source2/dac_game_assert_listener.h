#pragma once
// src: RTTI (.?AVCDACGameAssertListener@@ in server.dll & client.dll);
//      disasm server.dll:0x1a2ce0 & client.dll:0x699420 (123 B x2 = 246 B).
// Canonical Source 2 CDACGameAssertListener header.

#include <stddef.h>
#include <stdint.h>

struct AssertConVar_t {
    uint8_t m_OpaqueCvar[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before m_nValue (+0x58)
    int32_t m_nValue;           // +0x58
};
static_assert(offsetof(AssertConVar_t, m_nValue) == 0x58, "AssertConVar_t::m_nValue offset");

extern AssertConVar_t* g_pAssertCvar;

struct AssertUtlString_t {
    char* m_pString;

    AssertUtlString_t() : m_pString(nullptr) {}
    ~AssertUtlString_t() {
        if (m_pString) {
            Purge();
        }
    }
    void Purge();
    const char* Get() const { return m_pString ? m_pString : ""; }
};

struct AssertReporter_t {
    void Report(const char* pszFile, int nLine, const char* pszExpr, const char* pszMsg, const char* pszCond, const char* pszExtra, int nFlags);
};

extern AssertReporter_t g_AssertReporter;

class CDACGameAssertListener {
public:
    virtual int OnAssert(const char* pszModule, const char* pszCond, const char* pszFile, int nLine, const char* pszExpr, const char* pszMsg); // src: server.dll:0x1a2ce0, client.dll:0x699420
};
