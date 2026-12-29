#pragma once
// src: public SDK tier1/utlstring.h (CUtlConstStringBase, CUtlConstString: a constant string that keeps NULL for the empty text).
//      Shipped form: the assignment is expanded in CEconItemDescription::AddDescLine (client.dll:0x8f1c64: compare the
//      pointers, free the old text, duplicate a text that is not empty), the destructor in client.dll:0x8f1a80 and 0x8e7150.
#include <stddef.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "utlmemory.h" // g_pMemAlloc

class CUtlConstString {
public:
    CUtlConstString() : m_pString(nullptr) {}
    ~CUtlConstString() { Clear(); }

    void Clear() {
        if (m_pString) {
            g_pMemAlloc->Free(m_pString);
            m_pString = nullptr;
        }
    }

    // src: public SDK tier1/utlstring.h CUtlConstStringBase::Set; client.dll:0x8f1c64
    void Set(const char* pValue) {
        if (pValue != m_pString) {
            g_pMemAlloc->Free(m_pString);
            char* pNew = nullptr;
            if (pValue && *pValue) {
                int nLen = static_cast<int>(strlen(pValue));
                pNew = static_cast<char*>(g_pMemAlloc->Alloc(static_cast<size_t>(nLen) + 1));
                strcpy(pNew, pValue);
            }
            m_pString = pNew;
        }
    }

    const char* operator=(const char* pValue) {
        Set(pValue);
        return Get();
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    bool IsEmpty() const { return m_pString == nullptr; } // empty strings are kept as NULL

private:
    char* m_pString; // +0x00
};
static_assert(sizeof(CUtlConstString) == 0x08, "CUtlConstString size");
