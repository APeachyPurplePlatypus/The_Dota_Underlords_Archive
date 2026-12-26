#pragma once
// src: public/tier1/utlstring.h (Source 2 CUtlString is a single char*); out-of-line members:
//      CUtlString::Set client.dll:0xbf7c40, CUtlString::Purge client.dll:0xaf4d00,
//      CUtlString::operator=(const char*) client.dll:0xbf6550.

#include <stddef.h>

class CUtlString {
public:
    CUtlString() : m_pString(NULL) {}
    ~CUtlString() {
        if (m_pString)
            Purge();
    }

    CUtlString& operator=(const char* src);
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue);
    void Purge();

    char* m_pString;
};
static_assert(sizeof(CUtlString) == 0x08, "CUtlString size");
