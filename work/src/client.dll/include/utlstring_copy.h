#pragma once
// src: public/tier1/utlstring.h (CUtlString: one char* member; the copy constructor routes through Set(src.Get()));
//      callee CUtlString::Set matched at client.dll:0xbf7c40 / server.dll:0xbddc80 (work/src/tus/tier1_utlstring_assign.cpp)
class CUtlString {
public:
    CUtlString() : m_pString(nullptr) {}
    CUtlString(const CUtlString& string) : m_pString(nullptr) { Set(string.Get()); }
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue);
    char* m_pString;
};
