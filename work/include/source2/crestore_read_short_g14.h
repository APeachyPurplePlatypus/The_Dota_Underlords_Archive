#pragma once
// src: RTTI (.?AVCRestore@@ in server.dll & client.dll);
//      disasm server.dll:0x73d7f0 / client.dll:0x6fce40 (92 B x2, ReadShort, str "Restore underflow!\n",
//      Track B legacy src=None rebinds);
//      reads frozen source2/crestore_g11.h read-only.
// Canonical Source 2 CRestore::ReadShort extension header (0 duplicated fields).

#include <stddef.h>
#include <stdint.h>

#include "source2/crestore_g11.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

struct CSaveRestoreBufferCursor {
    char* m_pBaseData;     // +0x00
    char* m_pCurrentData;  // +0x08
    int32_t m_nSize;       // +0x10
    int32_t m_nBufferSize; // +0x14
};
static_assert(offsetof(CSaveRestoreBufferCursor, m_pCurrentData) == 0x08, "m_pCurrentData");
static_assert(offsetof(CSaveRestoreBufferCursor, m_nSize) == 0x10, "m_nSize");
static_assert(offsetof(CSaveRestoreBufferCursor, m_nBufferSize) == 0x14, "m_nBufferSize");

class IRestoreShortDataReader {
public:
    virtual uint16_t ReadShort() = 0;
};

// MI mirrors CRestore (CRestoreHeaderReader 0x40 B + secondary reader interface at +0x40),
// so m_pSaveData (+0x10) is addressed at [rcx - 0x30] inside the MI override.
class CRestoreShortReader : public CRestoreHeaderReader, public IRestoreShortDataReader {
public:
    uint16_t ReadShort() override; // src: server.dll:0x73d7f0, client.dll:0x6fce40 (92 B x2)
};
