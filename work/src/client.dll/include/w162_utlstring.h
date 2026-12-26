#pragma once
// src: public/tier1/utlstring.h (Source 2 CUtlString is a single char*); out-of-line members:
//      CUtlString::Set client.dll:0xbf7c40, CUtlString::Purge client.dll:0xaf4d00, CUtlString::Format client.dll:0xbf6df0.

#include <stddef.h>

class CUtlString {
public:
    CUtlString() : m_pString(NULL) {}
    CUtlString(const CUtlString& string) : m_pString(NULL) { Set(string.Get()); }
    ~CUtlString() {
        if (m_pString)
            Purge();
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue);
    void Purge();
    void Format(const char* pFormat, ...);

    char* m_pString;
};
static_assert(sizeof(CUtlString) == 0x08, "CUtlString size");
