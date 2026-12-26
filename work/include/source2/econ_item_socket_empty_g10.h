#pragma once
// src: RTTI (.?AVCItemSocket_Empty@@);
//      disasm server.dll:0x9bedf0 (241 B), client.dll:0x9173a0 (241 B).
// Source 2 CItemSocket_Empty localized description lookup header (uses g_pMemAlloc-backed operator new).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "tier0_memalloc.h"

struct SocketDescString {
    char* m_pString;

    static char* Duplicate(const char* pszVal) {
        size_t nLen = static_cast<int>(strlen(pszVal));
        char* pNew = static_cast<char*>(g_pMemAlloc->Alloc(nLen + 1));
        return strcpy(pNew, pszVal);
    }

    void Set(const char* pszVal) {
        if (pszVal == m_pString) {
            return;
        }
        g_pMemAlloc->Free(m_pString);
        m_pString = (pszVal && *pszVal) ? Duplicate(pszVal) : nullptr;
    }
};
static_assert(sizeof(SocketDescString) == 0x08, "SocketDescString size");

class ILocalizeView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual const char* FindSafe(const char* pszToken) = 0; // slot 17 (+0x88)
};

struct LocalizeWrapper {
    ILocalizeView* m_pLocalize;
    explicit LocalizeWrapper(ILocalizeView* pLoc) : m_pLocalize(pLoc) {}
    const char* FindSafe(const char* pszToken) const { return m_pLocalize->FindSafe(pszToken); }
    void ConstructString(char* pOut, int nOutSize, const char* pszFmt, int nNumArgs, ...);
};
static_assert(sizeof(LocalizeWrapper) == 0x08, "LocalizeWrapper size");

extern ILocalizeView* g_pLocalizeView;
extern LocalizeWrapper* g_pDefaultLocalizeWrapper;

// src: server.dll:0x3c3180, client.dll:0x3a6e00 (V_snprintf<12> stack char-array wrapper)
void FormatSocketCount(char (&buf)[12], const char* pszFmt, ...);

class CItemSocket_Empty {
public:
    virtual ~CItemSocket_Empty() {}
    virtual void GetLocalizedDesc(SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const;
};
