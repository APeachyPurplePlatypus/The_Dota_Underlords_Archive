#pragma once
// tier1 CUtlString - canonical shared declaration (i8, 2026-11-28).
// src: public/tier1/utlstring.h (Source SDK 2013 / CS:GO-era tier1 form: one char* member, AllocMemory(uint32),
//      SetDirect, Slice/Left/Right/DirName/StripFilename/UnqualifiedFilename ...), adjusted to this build:
//  - inline destructor tests m_pString and only then calls the out-of-line release
//    (server.dll 0x9919d0 -> 0xbdd1b0, client.dll 0xaf5110 -> 0xaf4d00; same shape in every recorded CUtlStringKV3 user).
//    That callee is FreeMemoryBlock (public Source 2 SDK name; frees without clearing m_pString), not Purge
//    (server.dll 0xbdce80), which the SDK destructor calls (rf1 2026-11-29, ra1 reference-target audit).
//  - user copy constructor (SDK form Set(string.Get())): shipped passes CUtlString by value indirectly
//    (client.dll 0x6c59d0), which only a non-trivial copy constructor gives on x64.
//  - move constructor (steal + clear): the shipped by-value returns of a named local (Slice client 0xbf7f50 /
//    server 0xbddee0, DirName client 0xbf6cf0) contain no copy and no destructor of the local.
//  - Access() returns the raw buffer pointer without the empty-string fallback (client.dll 0xaf5110 passes
//    [str] straight to V_StrTrim). guess: name from SDK 2013 CUtlString::Access.
// Out-of-line members live in tier1/utlstring.cpp (server.dll 0xbdc6f0-0xbde8c0, client.dll 0xbf6490-0xbf8900,
// host.dll 0x2a1bb0-0x2a24d0). m_pString stays public because recorded sources read it directly (SDK: private).
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>

class CUtlString {
public:
    typedef const char* AltArgumentType_t;

    enum TUtlStringPattern {
        PATTERN_NONE = 0x00000000,
        PATTERN_DIRECTORY = 0x00000001
    };

    CUtlString() : m_pString(nullptr) {}
    CUtlString(const char* pString) : m_pString(nullptr) { Set(pString); }
    CUtlString(const char* pString, int length) : m_pString(nullptr) { SetDirect(pString, length); }
    CUtlString(const CUtlString& string) : m_pString(nullptr) { Set(string.Get()); }
    CUtlString(CUtlString&& moveFrom) noexcept : m_pString(moveFrom.m_pString) { moveFrom.m_pString = nullptr; }
    ~CUtlString() {
        if (m_pString)
            FreeMemoryBlock();
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue);
    operator const char*() const { return Get(); }

    // Set directly and don't look for a null terminator in pValue; does nothing if pValue == String().
    void SetDirect(const char* pValue, int nChars);

    // for compatibility switching items from UtlSymbol
    const char* String() const { return Get(); }

    char* Access() { return m_pString; }

    int Length() const { return m_pString ? (int)strlen(m_pString) : 0; }
    bool IsEmpty() const { return !m_pString || m_pString[0] == 0; }

    // Sets the length (used to serialize into the buffer); adds a null terminator.
    void SetLength(int nLen);
    char* GetForModify();
    void Clear();
    void Purge();
    // src: public Source 2 SDK tier1/utlstring.h (private `void FreeMemoryBlock();` next to AllocMemoryBlock). The
    // out-of-line release called by the inline destructor: server.dll 0xbdd1b0, client.dll 0xaf4d00, host.dll 0x2a20e0
    // (`g_pMemAlloc->Free(m_pString)` as a tail jump, m_pString not cleared). NOT Purge (server.dll 0xbdce80 /
    // client.dll 0xbf6cc0: test, free, clear). Public here because m_pString is (SDK: private).
    void FreeMemoryBlock();

    void ToLowerFast();
    void ToUpperFast();

    void Append(const char* pAddition, int nChars);
    void Append(const char* pchAddition);
    void Append(const char chAddition) {
        char temp[2] = { chAddition, 0 };
        Append(temp);
    }

    void StripTrailingSlash();
    void FixSlashes(char cSeparator = '\\');

    void TrimLeft(char cTarget);
    void TrimLeft(const char* szTargets = "\t\r\n ");
    void TrimRight(char cTarget);
    void TrimRight(const char* szTargets = "\t\r\n ");
    void Trim(char cTarget);
    void Trim(const char* szTargets = "\t\r\n ");

    bool IsEqual_CaseSensitive(const char* src) const;
    bool IsEqual_CaseInsensitive(const char* src) const;

    CUtlString& operator=(const CUtlString& src);
    // Takes the text: reads the source, releases the old text, stores, clears the source; no self test. Three shipped expansions
    // agree on it: server.dll:0x41a56c (ReloadedSceneNode_t's move assignment), 0x792f20 and client.dll:0x7a0250
    // (`str = str.GetBaseFilename()`).
    CUtlString& operator=(CUtlString&& moveFrom) noexcept {
        char* pString = moveFrom.m_pString;
        if (m_pString)
            FreeMemoryBlock();
        m_pString = pString;
        moveFrom.m_pString = nullptr;
        return *this;
    }
    CUtlString& operator=(const char* src);

    bool operator==(const CUtlString& src) const;
    bool operator!=(const CUtlString& src) const { return !operator==(src); }

    CUtlString& operator+=(const CUtlString& rhs);
    CUtlString& operator+=(const char* rhs);
    CUtlString& operator+=(char c);
    CUtlString& operator+=(int rhs);
    CUtlString& operator+=(double rhs);

    CUtlString operator+(const char* pOther) const;
    CUtlString operator+(const CUtlString& other) const;
    CUtlString operator+(int rhs) const;

    bool MatchesPattern(const CUtlString& Pattern, int nFlags = 0) const;

    char operator[](int i) const;

    int Format(const char* pFormat, ...);
    int FormatV(const char* pFormat, va_list marker);

    // Get a copy of part of the string; negative indices wrap around from the end.
    CUtlString Slice(int32_t nStart = 0, int32_t nEnd = 0x7fffffff) const;
    CUtlString Left(int32_t nChars) const;
    CUtlString Right(int32_t nChars) const;
    CUtlString Replace(char cFrom, char cTo) const;
    // third parameter: this build's Replace takes a case-sensitivity flag and forwards it to Remove when pszTo is null
    // (client.dll 0xbf7890 -> 0xbf7690). guess: parameter name and default.
    CUtlString Replace(const char* pszFrom, const char* pszTo, bool bCaseSensitive = false) const;
    CUtlString Remove(const char* pTextToRemove, bool bCaseSensitive) const;
    CUtlString AbsPath(const char* pStartingDir = nullptr) const;
    CUtlString UnqualifiedFilename() const;
    CUtlString DirName() const;
    CUtlString StripExtension() const;
    CUtlString StripFilename() const;
    CUtlString GetBaseFilename() const;
    CUtlString GetExtension() const;

    static CUtlString PathJoin(const char* pStr1, const char* pStr2);

    static int __cdecl SortCaseInsensitive(const CUtlString* pString1, const CUtlString* pString2);
    static int __cdecl SortCaseSensitive(const CUtlString* pString1, const CUtlString* pString2);

    static const CUtlString& GetEmptyString();

    // AllocMemory allocates enough space for length characters plus a terminating zero. Previous characters are
    // preserved, the buffer is null-terminated, new characters are not touched.
    char* AllocMemory(uint32_t length);

    char* m_pString;
};
static_assert(sizeof(CUtlString) == 0x08, "CUtlString size mismatch");
