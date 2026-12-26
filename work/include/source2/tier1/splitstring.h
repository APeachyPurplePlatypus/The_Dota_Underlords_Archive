#pragma once
// src: public/tier1/strtools.h (`host.dll:0x2a4cd0..0x2a4d4e`, CSplitString::~CSplitString(), 126 B)
// Source 2 tier1 CSplitString, public SDK form: a CUtlVector<char*> of pointers into one owned copy of the string.

#include "utlvector.h"

class CSplitString : public CUtlVector<char*, CUtlMemory<char*, int> > {
public:
    // public SDK constructors (tier1/strtools.h)
    CSplitString(const char* pString, const char* pSeparator);                     // src: server.dll:0xbf5810
    CSplitString(const char* pString, const char** pSeparators, int nSeparators);
    ~CSplitString(); // src: host.dll:0x2a4cd0 (126 B)

    char* m_szBuffer; // +0x18  a copy of original string, with '\0' instead of separators

private:
    void Construct(const char* pString, const char** pSeparators, int nSeparators); // src: host.dll:0x2a4d50
};
static_assert(offsetof(CSplitString, m_szBuffer) == 0x18, "CSplitString::m_szBuffer offset");
static_assert(sizeof(CSplitString) == 0x20, "CSplitString size");
