// tier1/utlstring.cpp - CUtlString out-of-line members (one translation unit).
// src: public/tier1/utlstring.h + tier1/utlstring.cpp (Source SDK 2013 / CS:GO-era tier1 form); str "CUtlString::FormatV",
//      "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\utlstring.cpp" (client.dll 0xbf6e20, server.dll 0xbdcef0).
//      Library range: server.dll 0xbdc6f0-0xbde8c0, client.dll 0xbf6490-0xbf8900, host.dll 0x2a1bb0-0x2a24d0.
// Recipe: tier1 area, toolset 14.29 valve /Ob3 /fp:fast (the shipped library inlines AllocMemory / SetDirect / Slice /
//      Append / operator+= into their callers, which needs /Ob3; see work/notes/tier1-ob3-evidence-i8.md).
// Byte-identical on it (both comparators, --strict-refs; c = client.dll, s = server.dll, h = host.dll):
//   operator=(const CUtlString&) c 0xbf6490 s 0xbdc6f0 h 0x2a1bb0; operator=(const char*) c 0xbf6550 s 0xbdc7b0 h 0x2a1c70;
//   operator+(const CUtlString&) / operator+(const char*) c 0xbf6690, 0xbf67c0 s 0xbdc8f0, 0xbdca20;
//   operator+=(const CUtlString&) c 0xbf68f0 s 0xbdcb50; operator+=(char) c 0xbf69b0;
//   operator+=(const char*) c 0xbf6a50 s 0xbdcc10 h 0x2a1d30; Append(const char*) c 0xbf6b10 s 0xbdccd0;
//   Append(const char*, int) c 0xbf6bd0 s 0xbdcd90; Purge c 0xbf6cc0 s 0xbdce80; DirName c 0xbf6cf0;
//   Format c 0xbf6df0 s 0xbdcec0 h 0x2a1df0; GetForModify s 0xbdd3a0; Left c 0xbf7590 s 0xbdd6c0;
//   Remove c 0xbf7690 s 0xbdd7c0; Right c 0xbf7b50; Set c 0xbf7c40 s 0xbddc80 h 0x2a22d0; SetDirect c 0xbf7d00;
//   Slice c 0xbf7f50 s 0xbddee0; TrimLeft(const char*) c 0xbf8410 s 0xbde3a0; UnqualifiedFilename c 0xbf8690.
// Not yet matched (all contain SetLength; see work/notes/client.dll-0xbf7e40.md): SetLength c 0xbf7e40 (196/200 B, the
//   zero of prevLen is hoisted above the null test), StripTrailingSlash c 0xbf81c0, StripFilename c 0xbf8040,
//   TrimRight c 0xbf8560, Trim c 0xbf82e0, FormatV c 0xbf6e20 (687/689 B). Replace(const char*, const char*, bool)
//   c 0xbf7890 is 695/695 B with one lea operand order different (insn 68).
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/tier1/utlstringbuilder.h"

extern "C" {
__declspec(dllimport) void CMemAllocSystemInitialize();                  // src: imp:tier0.dll!CMemAllocSystemInitialize
__declspec(dllimport) bool _V_StripLastDir(char* dirName, int maxlen);   // src: imp:tier0.dll!_V_StripLastDir
__declspec(dllimport) void V_StripTrailingSlash(char* ppath);            // src: imp:tier0.dll!V_StripTrailingSlash
__declspec(dllimport) const char* V_UnqualifiedFileName(const char* in); // src: imp:tier0.dll!V_UnqualifiedFileName
__declspec(dllimport) int V_strnlen(const char* pStr, int nMaxLen);      // src: imp:tier0.dll!V_strnlen
}
__declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2); // src: imp:tier0.dll!V_stricmp_fast
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch); // src: imp:tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z



// tier0 logging / fatal-error plumbing used by Plat_FatalError-style checks.
enum LoggingSeverity_t {
    LS_MESSAGE = 0,
    LS_WARNING = 1,
    LS_ASSERT = 2,
    LS_ERROR = 3,
    LS_HIGHEST_SEVERITY = 4
};
enum LoggingResponse_t { LR_CONTINUE = 0 };

struct LeafCodeInfo_t {
    const char* m_pszFileName;
    int m_nLine;
    const char* m_pszFunctionName;
    LeafCodeInfo_t(const char* pszFileName, int nLine, const char* pszFunctionName);
};

struct MiniDumpUserStream_t {
    const void* m_pData;
    size_t m_nSize;
    MiniDumpUserStream_t(const void* pData, size_t nSize);
};

struct MiniDumpOptions_t {
    const char* m_pszPrefix;
    uint32_t m_nFlags;
    MiniDumpUserStream_t m_Stream;
    void* m_pReserved;
    MiniDumpOptions_t(const char* pszPrefix, uint32_t nFlags, const MiniDumpUserStream_t& stream);
};

extern "C" __declspec(dllimport) extern int LOG_GENERAL;
extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const LeafCodeInfo_t& code, const char* pMessageFormat, ...);
extern "C" __declspec(dllimport) bool Plat_ShouldCollectMiniDumpsForFatalErrors();
extern "C" __declspec(dllimport) uint32_t GetDefaultMiniDumpTypeFlags();
extern "C" __declspec(dllimport) void InvokeMiniDumpHandler(void* pExceptionInfo, const MiniDumpOptions_t& opts, bool bFull);
extern "C" __declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int nCode);
extern "C" __declspec(dllimport) int V_vsnprintfSize(char* pDest, int maxLen, const char* pFormat, va_list params); // src: imp:tier0.dll!V_vsnprintfSize

#define UTLSTRING_FATAL(line, ...) \
    do { \
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) { \
            LoggingSystem_Log(LOG_GENERAL, LS_HIGHEST_SEVERITY, \
                LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\utlstring.cpp", line, __FUNCTION__), __VA_ARGS__); \
        } \
        if (Plat_ShouldCollectMiniDumpsForFatalErrors()) { \
            MiniDumpOptions_t opts("error", GetDefaultMiniDumpTypeFlags(), MiniDumpUserStream_t(nullptr, 0)); \
            InvokeMiniDumpHandler(nullptr, opts, true); \
        } \
        Plat_ExitProcess(1); \
    } while (0)

// AllocMemory allocates enough space for length characters plus a terminating zero (SDK: realloc(m_pString, length + 1),
// which the tier0 allocator serves as Realloc or Alloc after making sure it is initialised).
char* CUtlString::AllocMemory(uint32_t length) {
    CMemAllocSystemInitialize();
    char* pMemoryBlock;
    if (m_pString)
        pMemoryBlock = (char*)g_pMemAlloc->Realloc(m_pString, length + 1);
    else
        pMemoryBlock = (char*)g_pMemAlloc->Alloc(length + 1);
    m_pString = pMemoryBlock;
    m_pString[length] = 0;
    return pMemoryBlock;
}

void CUtlString::SetDirect(const char* pValue, int nChars) {
    if (pValue && nChars > 0) {
        if (pValue == m_pString)
            return; // Realloc in AllocMemory might move pValue's location resulting in a bad memcpy.
        AllocMemory(nChars);
        memcpy(m_pString, pValue, nChars);
    } else {
        Purge();
    }
}

void CUtlString::Set(const char* pValue) {
    int length = pValue ? (int)strlen(pValue) : 0;
    SetDirect(pValue, length);
}

void CUtlString::Purge() {
    if (m_pString) {
        g_pMemAlloc->Free(m_pString);
        m_pString = nullptr;
    }
}

// src: public Source 2 SDK tier1/utlstring.h (`void FreeMemoryBlock();`). server.dll 0xbdd1b0, host.dll 0x2a20e0 (20 B
//      leaf without .pdata: `g_pMemAlloc->Free(m_pString)` as a tail jump; client.dll calls an identical leaf at 0xaf4d00).
//      The library members are laid out in name order here (Format 0xbdcec0, FormatV 0xbdcef0, <this> 0xbdd1b0,
//      GetForModify 0xbdd3a0), which fits the name. The inline destructor calls it; in this TU it is expanded inline
//      (Slice / Left / Right return paths).
void CUtlString::FreeMemoryBlock() {
    g_pMemAlloc->Free(m_pString);
}

// Sets the length (used to serialize into the buffer)
void CUtlString::SetLength(int nLen) {
    if (nLen > 0) {
        int nOldLen = Length();
        int prevLen = (nOldLen != 0 || m_pString != nullptr) ? (nOldLen + 1) : 0;
        AllocMemory(nLen);
        if (nLen > prevLen)
            memset(m_pString + prevLen, 0xff, nLen - prevLen);
    } else {
        Purge();
    }
}

void CUtlString::StripTrailingSlash() {
    if (IsEmpty())
        return;

    int nLastChar = Length() - 1;
    char c = m_pString[nLastChar];
    if (c == '\\' || c == '/')
        SetLength(nLastChar);
}

CUtlString CUtlString::DirName() const { // src: client.dll:0xbf6cf0
    CUtlString ret(this->String());
    _V_StripLastDir((char*)ret.Get(), ret.Length() + 1);
    V_StripTrailingSlash((char*)ret.Get());
    return ret;
}

int CUtlString::Format(const char* pFormat, ...) { // src: server.dll:0xbdcec0, client.dll:0xbf6df0
    va_list marker;
    va_start(marker, pFormat);
    int len = FormatV(pFormat, marker);
    va_end(marker);
    return len;
}

CUtlString CUtlString::Slice(int32_t nStart, int32_t nEnd) const { // src: client.dll:0xbf7f50, server.dll:0xbddee0
    int length = Length();
    if (length == 0)
        return CUtlString();

    if (nStart < 0)
        nStart = length - (-nStart % length);
    else if (nStart >= length)
        nStart = length;

    if (nEnd == 0x7fffffff)
        nEnd = length;
    else if (nEnd < 0)
        nEnd = length - (-nEnd % length);
    else if (nEnd >= length)
        nEnd = length;

    if (nStart >= nEnd)
        return CUtlString();

    const char* pIn = String();

    CUtlString ret;
    ret.SetDirect(pIn + nStart, nEnd - nStart);
    return ret;
}

// Grab a substring starting from the left or the right side.
CUtlString CUtlString::Left(int32_t nChars) const {
    return Slice(0, nChars);
}

CUtlString CUtlString::Right(int32_t nChars) const { // src: client.dll:0xbf7b50
    return Slice(-nChars);
}

CUtlString CUtlString::StripFilename() const {
    const char* pFilename = V_UnqualifiedFileName(Get()); // NOTE: returns 'Get()' on failure, never NULL
    int nCharsToCopy = pFilename - Get();
    CUtlString result;
    result.SetDirect(Get(), nCharsToCopy);
    result.StripTrailingSlash();
    return result;
}

char* CUtlString::GetForModify() {
    if (!m_pString) {
        // In general, we optimise away small mallocs for empty strings but if you ask for the non-const bytes, they must be writable.
        m_pString = (char*)g_pMemAlloc->Alloc(1);
        *m_pString = 0;
    }
    return m_pString;
}

void CUtlString::Append(const char* pAddition, int nChars) {
    int nLen = V_strnlen(pAddition, nChars);
    nChars = nChars < nLen ? nChars : nLen;
    if (!nChars)
        return;

    const int lhsLength(Length());
    const int requestedLength(lhsLength + nChars);
    AllocMemory(requestedLength);
    const int allocatedLength(requestedLength);
    const int copyLength(allocatedLength - lhsLength < nChars ? allocatedLength - lhsLength : nChars);
    memcpy(GetForModify() + lhsLength, pAddition, copyLength);
    m_pString[allocatedLength] = 0;
}

CUtlString& CUtlString::operator+=(const CUtlString& rhs) {
    const int lhsLength(Length());
    const int rhsLength(rhs.Length());

    if (!rhsLength)
        return *this;

    const int requestedLength(lhsLength + rhsLength);
    AllocMemory(requestedLength);
    memcpy(m_pString + lhsLength, rhs.m_pString, rhsLength);
    return *this;
}

CUtlString& CUtlString::operator+=(const char* rhs) {
    const int lhsLength(Length());
    const int rhsLength((int)strlen(rhs));
    const int requestedLength(lhsLength + rhsLength);

    if (!requestedLength)
        return *this;

    AllocMemory(requestedLength);
    memcpy(m_pString + lhsLength, rhs, rhsLength);
    return *this;
}

CUtlString& CUtlString::operator+=(char c) {
    const int lhsLength(Length());
    AllocMemory(lhsLength + 1);
    m_pString[lhsLength] = c;
    return *this;
}

CUtlString CUtlString::operator+(const char* pOther) const {
    CUtlString s = *this;
    s += pOther;
    return s;
}

CUtlString CUtlString::operator+(const CUtlString& other) const {
    CUtlString s = *this;
    s += other;
    return s;
}

void CUtlString::TrimLeft(const char* szTargets) {
    int i;

    if (IsEmpty())
        return;

    for (i = 0; m_pString[i] != 0; i++) {
        bool bWhitespace = false;

        for (int j = 0; szTargets[j] != 0; j++) {
            if (m_pString[i] == szTargets[j]) {
                bWhitespace = true;
                break;
            }
        }

        if (!bWhitespace)
            break;
    }

    // We have some whitespace to remove
    if (i > 0) {
        memcpy(m_pString, &m_pString[i], Length() - i);
        SetLength(Length() - i);
    }
}

void CUtlString::TrimRight(const char* szTargets) {
    const int nLastCharIndex = Length() - 1;
    int i;

    for (i = nLastCharIndex; i >= 0; i--) {
        bool bWhitespace = false;

        for (int j = 0; szTargets[j] != 0; j++) {
            if (m_pString[i] == szTargets[j]) {
                bWhitespace = true;
                break;
            }
        }

        if (!bWhitespace)
            break;
    }

    // We have some whitespace to remove
    if (i < nLastCharIndex) {
        m_pString[i + 1] = 0;
        SetLength(i + 2);
    }
}

void CUtlString::Trim(const char* szTargets) {
    TrimLeft(szTargets);
    TrimRight(szTargets);
}

CUtlString CUtlString::Remove(const char* pTextToRemove, bool bCaseSensitive) const {
    int nTextToRemoveLength = pTextToRemove ? (int)strlen(pTextToRemove) : 0;
    CUtlString outputString;
    const char* pSrc = Get();
    if (pSrc) {
        while (*pSrc) {
            const char* pNextOccurrence = bCaseSensitive ? strstr(pSrc, pTextToRemove) : V_stristr_fast(pSrc, pTextToRemove);
            if (!pNextOccurrence) {
                // append remaining string
                outputString += pSrc;
                break;
            }

            int nNumCharsToCopy = pNextOccurrence - pSrc;
            if (nNumCharsToCopy) {
                // append up to the undesired substring
                outputString.Append(pSrc, nNumCharsToCopy);
            }

            // skip the undesired substring
            pSrc = pNextOccurrence + nTextToRemoveLength;
        }
    }

    return outputString;
}

int CUtlString::FormatV(const char* pFormat, va_list marker) {
    char tmpBuf[900];
    tmpBuf[0] = 0;
    char* pBuf = tmpBuf;
    int nBufSize = sizeof(tmpBuf);

    int len;
    while ((len = V_vsnprintfSize(pBuf, nBufSize, pFormat, marker)) > 0) {
        if (len < nBufSize) {
            if (pBuf == tmpBuf)
                Set(pBuf);
            return len;
        }

        if (len > 100000000)
            UTLSTRING_FATAL(501, "%s: string format requested %d chars\n", __FUNCTION__, len);

        nBufSize = len + 1;
        SetLength(len);
        pBuf = m_pString;
    }

    Purge();
    return 0;
}

CUtlString CUtlString::Replace(const char* pszFrom, const char* pszTo, bool bCaseSensitive) const {
    if (!pszTo)
        return Remove(pszFrom, bCaseSensitive);

    int nFromLength = pszFrom ? (int)strlen(pszFrom) : 0;
    CUtlString outputString;
    const char* pSrc = Get();
    if (pSrc) {
        while (*pSrc) {
            const char* pNextOccurrence = bCaseSensitive ? strstr(pSrc, pszFrom) : V_stristr_fast(pSrc, pszFrom);
            if (!pNextOccurrence) {
                // append remaining string
                outputString += pSrc;
                break;
            }

            int nNumCharsToCopy = pNextOccurrence - pSrc;
            if (nNumCharsToCopy) {
                // append up to the replaced substring
                outputString.Append(pSrc, nNumCharsToCopy);
            }

            outputString += pszTo;

            // skip the replaced substring
            pSrc = pNextOccurrence + nFromLength;
        }
    }

    return outputString;
}

CUtlString& CUtlString::operator=(const CUtlString& src) {
    SetDirect(src.Get(), src.Length());
    return *this;
}

CUtlString& CUtlString::operator=(const char* src) {
    Set(src);
    return *this;
}

void CUtlString::Append(const char* pchAddition) {
    (*this) += pchAddition;
}

bool CUtlString::IsEqual_CaseInsensitive(const char* src) const {
    if (!src)
        return (Length() == 0);
    return (V_stricmp_fast(Get(), src) == 0);
}

CUtlString CUtlString::UnqualifiedFilename() const {
    const char* pFilename = V_UnqualifiedFileName(this->String());
    return CUtlString(pFilename);
}

// ---------------------------------------------------------------------------------------------------------------
// CUtlStringBuilder (public tier1/utlstring.cpp, Source SDK 2013 text; asserts compiled out, allocator calls as the
// release build makes them). src: server.dll:0xbdd3e0 / client.dll:0xbf72b0 InternalPrepareBuffer (527 B),
// server.dll:0xbddd40 / client.dll:0xbf7db0 Data::SetError (139 B in three chunks; MoveToHeap is expanded in it).
// ---------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Purpose: spill routine for making sure our buffer is big enough for an
//            incoming string set/modify.
//-----------------------------------------------------------------------------
char *CUtlStringBuilder::InternalPrepareBuffer( size_t nChars, bool bCopyOld, size_t nMinCapacity )
{
    // Don't use this class if you want a single 2GB+ string.
    static const size_t k_nMaxStringSize = 0x7FFFFFFFu;

    if ( nMinCapacity > k_nMaxStringSize )
    {
        SetError();
        return NULL;
    }

    bool bWasHeap = m_data.IsHeap();
    // add this to whatever we are going to grow so we don't start out too slow
    char *pszString = NULL;
    if ( nMinCapacity > MAX_STACK_STRLEN )
    {
        // Allocate 1.5 times what is requested, plus a small initial ramp
        // value so we don't spend too much time re-allocating tiny buffers.
        // A good allocator will prevent this anyways, but this makes it safer.
        // We cap it at +1 million to not get crazy.  Code actually avoides
        // computing power of two numbers since allocations almost always
        // have header/bookkeeping overhead. Don't do the dynamic sizing
        // if the user asked for a specific capacity.
        static const int k_nInitialMinRamp = 32;
        size_t nNewSize;
        if ( nMinCapacity > nChars )
            nNewSize = nMinCapacity;
        else
            nNewSize = nChars + Min<size_t>( (nChars >> 1) + k_nInitialMinRamp, k_nMillion );

        char *pszOld = m_data.Access();
        size_t nLenOld = m_data.Length();

        // order of operations is very important per comment
        // above. Make sure we copy it before changing m_data
        // in any way
        if ( bWasHeap && bCopyOld )
        {
            // maybe we'll get lucky and get the same buffer back.
            pszString = (char*)g_pMemAlloc->Realloc( pszOld, nNewSize + 1 );
            if ( !pszString )
            {
                SetError();
                return NULL;
            }
        }
        else // Either it's already on the stack; or we don't need to copy
        {
            // if the current pointer is on the heap, we aren't doing a copy
            // (or we would have used the previous realloc code. So
            // if we aren't doing a copy, don't use realloc since it will
            // copy the data if it needs to make a new allocation.
            if ( bWasHeap )
                g_pMemAlloc->Free( pszOld );

            pszString = (char*)g_pMemAlloc->Alloc( nNewSize + 1 );
            if ( !pszString )
            {
                SetError();
                return NULL;
            }

            // still need to do the copy if we are going from small buffer to large
            if ( bCopyOld )
                memcpy( pszString, pszOld, nLenOld ); // null will be added at end of func.
        }

        // just in case the user grabs .Access() and scribbles over the terminator at
        // 'length', make sure they don't run off the rails as long as they obey Capacity.
        // We don't offer this protection for the 'on stack' string.
        pszString[nNewSize] = '\0';

        m_data.Heap.m_pchString = pszString;
        m_data.Heap.m_nCapacity = (uint32_t)nNewSize; // capacity is the max #chars, not including the null.
        m_data.Heap.m_nLength = (uint32_t)nChars;
        m_data.Heap.sentinel = STRING_TYPE_SENTINEL;
    }
    else
    {
        // Rare case. Only happens if someone did a SetPtr with a length
        // less than MAX_STACK_STRLEN, or maybe a .Replace() shrunk the
        // length down.
        pszString = m_data.Stack.m_szString;
        m_data.Stack.SetBytesLeft( MAX_STACK_STRLEN - (uint8_t)nChars );

        if ( bWasHeap )
        {
            char *pszOldString = m_data.Heap.m_pchString;
            if ( bCopyOld )
                memcpy( pszString, pszOldString, nChars ); // null will be added at end of func.

            g_pMemAlloc->Free( pszOldString );
        }
    }

    pszString[nChars] = '\0';
    return pszString;
}

//-----------------------------------------------------------------------------
// Purpose:    Enable the error state, moving the string to the heap if
//            it isn't there.
//-----------------------------------------------------------------------------
void CUtlStringBuilder::Data::SetError( bool bEnableAssert )
{
    if ( HasError() )
        return;

    // This is not meant to be used as a status bit. Setting the error state should
    // mean something very unexpected happened that you would want a call stack for.
    // That is why this asserts unconditionally when the state is being flipped.

    MoveToHeap();

    Heap.sentinel = ( STRING_TYPE_SENTINEL | STRING_TYPE_ERROR );
}


//-----------------------------------------------------------------------------
// Purpose:    If the string is on the stack, move it to the heap.
//            create a null heap string if memory can't be allocated.
//            Callers of this /need/ the string to be in the heap state
//            when done.
//-----------------------------------------------------------------------------
bool CUtlStringBuilder::Data::MoveToHeap()
{
    bool bSuccess = true;

    if ( !IsHeap() )
    {
        // try to recover the string at the point of failure, to help with debugging
        size_t nLen = Length();
        char *pszHeapString = (char*)g_pMemAlloc->Alloc( nLen+1 );
        if ( pszHeapString )
        {
            // get the string copy before corrupting the stack union
            char *pszStackString = Access();
            memcpy( pszHeapString, pszStackString, nLen );
            pszHeapString[nLen] = 0;

            Heap.m_pchString = pszHeapString;
            Heap.m_nLength = (uint32_t)nLen;
            Heap.m_nCapacity = (uint32_t)nLen;
            Heap.sentinel = STRING_TYPE_SENTINEL;
        }
        else
        {
            Heap.m_pchString = NULL;
            Heap.m_nLength = 0;
            Heap.m_nCapacity = 0;
            bSuccess = false;
            Heap.sentinel = ( STRING_TYPE_SENTINEL | STRING_TYPE_ERROR );
        }
    }

    return bSuccess;
}
