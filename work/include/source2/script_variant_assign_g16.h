#pragma once
// src: disasm server.dll / client.dll CScriptVariant typed assignment & string helpers:
//      AssignVector/4D/QAngle: 0x0a2f40/0x255060 (160 B), 0x0a2fe0/0x255100 (166 B), 0x0a3090/0x2551b0 (160 B, exact-refs);
//      AsCStringFull:          0x0b40a0/0x1b8740 (80 B);
//      AssignFromHolder:       0x0a0260/0x6e54a0 (99 B);
//      reuses frozen vscript_binding_g15.h & mathlib_types.h read-only (0 shadow structs).
// Canonical Source 2 CScriptVariant typed vector/angle assignment & string conversion header.

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/vscript_binding_g15.h"

extern char g_szScriptVariantStrBuf[512];    // src: server.dll:0x1298be0
extern char g_szScriptVariantAssignBuf[512]; // src: server.dll:0x125e370

struct CScriptVariantAssign : public CScriptVariant {
    void ToString(char* pBuf, int32_t nBufSize) const; // src: server.dll:0x0a35d0

    void AssignVector(const Vector& val, bool bCopy);
    void AssignVector4D(const Quaternion& val, bool bCopy);
    void AssignQAngle(const QAngle& val, bool bCopy);
    const char* AsCStringFull() const;
};
static_assert(sizeof(CScriptVariantAssign) == sizeof(CScriptVariant), "CScriptVariantAssign size");

struct ScriptVariantHolder_t {
    void* m_pOwner;                 // +0x00
    void* m_pContext;               // +0x08
    CScriptVariantAssign m_Variant; // +0x10 (+0x18 m_nType)
};
static_assert(offsetof(ScriptVariantHolder_t, m_Variant) == 0x10, "ScriptVariantHolder_t::m_Variant offset");

struct CScriptVariantStrTarget {
    void AssignCString(const char* pszValue); // src: server.dll:0x0a0350
    void AssignFromHolder(const ScriptVariantHolder_t* pHolder);
};
