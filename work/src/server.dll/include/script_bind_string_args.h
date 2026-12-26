#pragma once
// src: server.dll VScript binding wrappers (string argument family, FUN_4134a0 and neighbours)
#include "../../../include/source2/vscript_binding_g15.h"

// src: server.dll:0xa35d0 (formats any script value into a caller buffer)
bool ScriptVariant_ToString(const CScriptVariant* pVar, char* pBuf, int nBufLen);
extern char g_szScriptStringScratch[512]; // src: server.dll:0x125e370

enum { SCRIPT_TYPE_STRING_PTR = 30 };

// Resolves argument as a C string; non-strings are formatted into the shared scratch buffer.
// forceinline: shipped binary inlines ScriptArg_AsString at all ScriptBind call sites (separate TUs in shipped build; packing >11 wrappers into one TU hits MSVC per-TU inline cap)
__forceinline const char* ScriptArg_AsString(const CScriptVariant* pArg) {
    const char* psz;
    if (pArg->m_nType == SCRIPT_TYPE_STRING_PTR) {
        psz = pArg->m_pszString;
    } else if (pArg->m_nType == SCRIPT_FIELD_CSTRING) {
        psz = pArg->m_pszString ? pArg->m_pszString : "";
    } else {
        ScriptVariant_ToString(pArg, g_szScriptStringScratch, sizeof(g_szScriptStringScratch));
        psz = g_szScriptStringScratch;
    }
    return psz;
}
inline uint64_t ScriptArg_Raw(const CScriptVariant* pArg) { return *reinterpret_cast<const uint64_t*>(pArg); }
