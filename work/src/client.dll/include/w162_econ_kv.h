#pragma once
// src: game/shared/econ/econ_item_schema.h + public/tier1/keyvalues.h, utlstring.h, utlsymbollarge.h
//      (econ schema KeyValues readers shared by client.dll and server.dll).
// Own declarations for the econ definition BInitFromKV readers. Only out-of-line callees are declared;
// the inline bodies are the tier1 ones these readers expand at every call site.
//   KeyValues::GetName           client.dll:0xbfd9a0
//   KeyValues::FindKey(symbol)   client.dll:0xbfd270
//   KeyValues::FindKey(name)     client.dll:0xbfd230
//   KeyValues::GetString(value)  client.dll:0xbfe100 (value of this key: default, out buffer, max length)
//   KeyValues::GetString(name)   client.dll:0xbfdb60
//   KeyValues::GetInt(name)      client.dll:0xbfd8d0
//   KeyValues::GetFirstSubKey    client.dll:0xbfd710
//   KeyValues::GetNextKey        client.dll:0xbfda70
//   CKeyValuesSymbol::ctor       client.dll:0xbfc660
//   CUtlSymbolTableLarge::AddString client.dll:0x930a40, table pointer client.dll:0x118fcc0
//   CUtlString::Format           client.dll:0xbf6df0, CUtlString::Set 0xbf7c40, CUtlString::Purge 0xaf4d00
//   CFmtStrN<256>::CFmtStrN      client.dll:0x090530

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../../../include/source2/tier1/utlvector.h"

// ---- tier1 strings ----
#include "../../../include/source2/tier1/utlstring.h"
#include "w162_fmtstr.h"



// ---- tier1 large symbols ----
class CUtlSymbolLarge {
public:
    CUtlSymbolLarge() : m_pString(NULL) {}

    bool IsValid() const { return m_pString != NULL; }
    const char* String() const { return m_pString ? m_pString : ""; }

    const char* m_pString;
};
static_assert(sizeof(CUtlSymbolLarge) == 0x08, "CUtlSymbolLarge size");

class CUtlSymbolTableLarge {
public:
    CUtlSymbolLarge AddString(const char* pString, int nLength);
    CUtlSymbolLarge AddString(const char* pString) {
        return AddString(pString, pString ? (int)strlen(pString) : 0);
    }
};

// Shared string table the econ schema definitions intern their strings in.
extern CUtlSymbolTableLarge* g_pEconSymbolTable; // src: client.dll:0x118fcc0

// ---- tier1 KeyValues ----
class CKeyValuesSymbol {
public:
    explicit CKeyValuesSymbol(const char* pszName);

    uint32_t m_nSymbol;
};
static_assert(sizeof(CKeyValuesSymbol) == 0x04, "CKeyValuesSymbol size");

class KeyValues {
public:
    const char* GetName() const;

    KeyValues* FindKey(const char* keyName, bool bCreate = false);
    KeyValues* FindKey(CKeyValuesSymbol keySymbol) const;

    KeyValues* GetFirstSubKey();
    KeyValues* GetNextKey();

    const char* GetString(const char* keyName = NULL, const char* defaultValue = "", char* pszOut = NULL, uint32_t maxlen = 0);
    int GetInt(const char* keyName = NULL, int defaultValue = 0);

    // value of this key itself
    const char* GetStringValue(const char* defaultValue = "", char* pszOut = NULL, uint32_t maxlen = 0);

    const char* GetString(CKeyValuesSymbol keySymbol, const char* defaultValue = "") {
        KeyValues* pKey = FindKey(keySymbol);
        return pKey ? pKey->GetStringValue(defaultValue) : defaultValue;
    }
};

// ---- econ schema init helpers ----
#define SCHEMA_INIT_CHECK(expr, ...)            \
    if (!(expr)) {                              \
        CUtlString strErr;                      \
        strErr.Format(__VA_ARGS__);             \
        if (pVecErrors)                         \
            pVecErrors->AddToTail(strErr);      \
        return false;                           \
    }

#define SCHEMA_INIT_SUCCESS() (NULL == pVecErrors || 0 == pVecErrors->Count())

extern "C" int sscanf(const char* buffer, const char* format, ...);
