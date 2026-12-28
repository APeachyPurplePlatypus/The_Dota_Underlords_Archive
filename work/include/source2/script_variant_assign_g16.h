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
#include <string.h>
#include "source2/vscript_binding_g15.h"

extern char g_szScriptVariantStrBuf[512];    // src: server.dll:0x1298be0
extern char g_szScriptVariantAssignBuf[512]; // src: server.dll:0x125e370

struct CScriptVariantAssign : public CScriptVariant {
    void ToString(char* pBuf, int32_t nBufSize) const; // src: server.dll:0x0a35d0

    // src: public Source 2 SDK public/variant.h (CVariantBase::Free, Clear, CopyData)
    void Free() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pHandle);
            m_nFlags &= static_cast<uint16_t>(~1u);
        }
    }
    void Clear() {
        Free();
        m_uint64 = 0;
        m_nType = SCRIPT_FIELD_VOID;
    }
    void CopyData(const char* pszSource, bool bForceCopy = false) {
        Clear();
        m_nType = SCRIPT_FIELD_STRING;
        if (pszSource && bForceCopy) {
            int nLength = static_cast<int>(strlen(pszSource)) + 1;
            m_pszString = static_cast<const char*>(g_pMemAlloc->Alloc(static_cast<uint32_t>(nLength)));
            memcpy(m_pHandle, pszSource, nLength);
            m_nFlags |= 1;
        } else {
            m_pszString = pszSource;
        }
    }
    void CopyData(const Vector2D& source) {
        Clear();
        m_nType = SCRIPT_FIELD_VECTOR2D;
        Vector2D* pCopy = static_cast<Vector2D*>(g_pMemAlloc->Alloc(sizeof(Vector2D)));
        m_pHandle = pCopy;
        pCopy->x = source.x;
        pCopy->y = source.y;
        m_nFlags |= 1;
    }
    void CopyData(const Quaternion& source) {
        Clear();
        m_nType = SCRIPT_FIELD_QUATERNION;
        m_pHandle = g_pMemAlloc->Alloc(sizeof(Quaternion));
        *static_cast<Quaternion*>(m_pHandle) = source;
        m_nFlags |= 1;
    }

    void AssignVector(const Vector& val, bool bCopy);
    void AssignVector4D(const Quaternion& val, bool bCopy);
    void AssignQAngle(const QAngle& val, bool bCopy);
    const char* AsCStringFull() const;
    bool AssignTo(CScriptVariantAssign* pDest) const; // src: server.dll:0xb30f30, client.dll:0xa5e840
    bool AssignTo(double* pDest) const;               // src: server.dll:0xb30d90, client.dll:0xa5e6a0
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
