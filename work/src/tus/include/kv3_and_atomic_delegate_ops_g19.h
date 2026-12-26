#pragma once
// src: disasm server.dll:0x433bd0/client.dll:0x301860 (99 B x2, ch=1, 2 rows; float-parsing delegate invoker).
// Standalone Source 2 float-parsing delegate header (16 B struct, zero filler/spacers).

#include <stddef.h>
#include <stdint.h>

bool ParseFloatValue(const char* pszStr, float* pOutValue);

struct CFloatParseDelegate {
    void* m_pTarget;                                                 // +0x00
    void (*m_pfnCallback)(void*, void*, void*, void*, const float*); // +0x08

    void Invoke(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, const char* pszFloatStr) const;
};
static_assert(offsetof(CFloatParseDelegate, m_pfnCallback) == 0x08, "CFloatParseDelegate::m_pfnCallback");
static_assert(sizeof(CFloatParseDelegate) == 0x10, "CFloatParseDelegate size");
