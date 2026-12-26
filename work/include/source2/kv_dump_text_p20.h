#pragma once
// src: RTTI (.?AVCKeyValuesDumpContextToLoggingChannel@@ in server.dll);
//      str "<< NULL >>\n", " ", "int( %d = 0x%X )", "float( %f )", "ptr( 0x%p )",
//          "%ls [wstring, len = %d]", "u64( %lld = 0x%llX )", "\n";
//      imp (tier0.dll!KeyValuesSystem, tier0.dll!V_snprintf, tier0.dll!g_pMemAlloc);
//      disasm server.dll:0xbe2010 (KvWriteIndent, 137 B) & 0xbe20c0 (KvWriteValue, 740 B).
// Standalone Source 2 server KeyValues dump context text-formatting header
// (derives directly from frozen server_kv_dump_log.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero ODR duplicates).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include <malloc.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "source2/tier0_memalloc.h"
#include "source2/server_kv_dump_log.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

struct CKVLogDumpValueNode : public CKVLogDumpNode {
    int32_t GetInt(const char* pszKey, int32_t nDefault);          // src: server.dll:0xbe0a50
    float GetFloat(const char* pszKey, float flDefault);           // src: server.dll:0xbe0910
    const wchar_t* GetWString(const wchar_t* pwszDefault, const char* pszKey, void* pUnused); // src: server.dll:0xbe13c0
};
static_assert(sizeof(CKVLogDumpValueNode) == 0x10, "CKVLogDumpValueNode size");

class CKeyValuesDumpContextTextFormatter : public CKeyValuesDumpContextToLoggingChannel {
public:
    bool KvWriteIndent(int32_t nIndentLevel) override; // server.dll:0xbe2010 (137 B)
    bool KvWriteValue(CKVLogDumpValueNode* pVal, int32_t nIndentLevel); // server.dll:0xbe20c0 (740 B)
};
static_assert(sizeof(CKeyValuesDumpContextTextFormatter) == 0x10, "CKeyValuesDumpContextTextFormatter size");
