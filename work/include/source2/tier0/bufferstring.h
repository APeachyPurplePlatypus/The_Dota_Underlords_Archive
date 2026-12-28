#pragma once
// src: public/tier0/bufferstring.h (public Source 2 SDK form); method signatures are the tier0.dll export names
//      (?Insert@CBufferString@@QEAAPEBDHPEBDH_N@Z ...), layout from server.dll:0xbcf760 / host.dll:0x2888a0.
// Canonical tier0 CBufferString. The out-of-line members live in tier0.dll and are imported.

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

enum EStringConvertErrorPolicy : int; // src: imp name ?UnicodeCaseConvert@CBufferString@@QEAAHHW4EStringConvertErrorPolicy@@@Z

class CBufferString {
public:
    // src: imp name ?Relinquish@CBufferString@@QEAAPEADW4EAllocationOption_t@1@@Z (enumerators unknown in this build)
    enum EAllocationOption_t : int;

    enum EAllocationFlags {
        LENGTH_MASK = 0x3FFFFFFF,
        ALLOW_HEAP_ALLOCATION = 0x80000000,
        STACK_ALLOCATED_MARKER = 0x40000000,
    };

    CBufferString(int nInitialAllocated = 0) {
        m_nLength = 0;
        m_pString = nullptr;
        m_nAllocatedSize = static_cast<uint32_t>(nInitialAllocated) | ALLOW_HEAP_ALLOCATION | STACK_ALLOCATED_MARKER;
    }
    ~CBufferString() { Purge(0); }

    // ---- inline accessors (bodies evidenced at server.dll:0xbcfc00, 0xbd03f0, 0xbfc440, 0xbfa7c0) ----
    int Length() const { return m_nLength & LENGTH_MASK; }
    uint32_t AllocatedNum() const { return m_nAllocatedSize & LENGTH_MASK; }
    bool IsStackAllocated() const { return (m_nAllocatedSize & STACK_ALLOCATED_MARKER) != 0; }
    bool IsHeapAllocationAllowed() const { return (m_nAllocatedSize & ALLOW_HEAP_ALLOCATION) != 0; }

    char* Base() { return IsStackAllocated() ? m_szString : m_pString; }
    const char* Base() const { return IsStackAllocated() ? m_szString : m_pString; }
    const char* Get() const {
        if (m_nAllocatedSize & STACK_ALLOCATED_MARKER) {
            return m_szString;
        }
        return AllocatedNum() > 0 ? m_pString : "";
    }

    void Clear() {
        if ((m_nAllocatedSize & LENGTH_MASK) > 0) {
            char* pBuf = (m_nAllocatedSize & STACK_ALLOCATED_MARKER) ? m_szString : m_pString;
            pBuf[0] = '\0';
        }
        m_nLength &= ~LENGTH_MASK;
    }

    const char* Set(const char* pString, int nCount = -1, bool bIgnoreAlignment = false) {
        Clear();
        return Insert(0, pString, nCount, bIgnoreAlignment);
    }
    const char* Append(const char* pString, int nCount = -1, bool bIgnoreAlignment = false) {
        return Insert(Length(), pString, nCount, bIgnoreAlignment);
    }
    void AppendChar(char ch) { Insert(Length(), &ch, 1, false); }

    // ---- tier0.dll exports (signatures = the decorated names) ----
    __declspec(dllimport) const char* AppendConcat(int nCount, const char* const* pStrings, const int* pLengths, bool bIgnoreAlignment = false);
    __declspec(dllimport) const char* AppendConcat(const char* pFirst, const char* pSecond, ...);
    __declspec(dllimport) const char* AppendConcatV(const char* pFirst, const char* pSecond, va_list args, bool bIgnoreAlignment = false);
    __declspec(dllimport) int AppendFormat(const char* pFormat, ...);
    __declspec(dllimport) int AppendFormatV(const char* pFormat, va_list args);
    __declspec(dllimport) const char* AppendRepeat(char ch, int nCount, bool bIgnoreAlignment = false);
    __declspec(dllimport) const char* ComposeFileName(const char* pPath, const char* pFile, char chSeparator);
    __declspec(dllimport) const char* Concat(const char* pFirst, const char* pSecond, ...);
    __declspec(dllimport) const char* ConvertIn(const wchar_t* pData, int nCount, bool bIgnoreAlignment = false);
    __declspec(dllimport) const char* DefaultExtension(const char* pExtension);
    __declspec(dllimport) int EnsureAddedCapacity(int nChars, char** ppBase, bool bGrow, bool bIgnoreAlignment);
    __declspec(dllimport) int EnsureCapacity(int nChars, char** ppBase, bool bGrow, bool bIgnoreAlignment);
    __declspec(dllimport) char* EnsureLength(int nChars, bool bIgnoreAlignment = false, int* pNewCapacity = nullptr);
    __declspec(dllimport) char* EnsureOwnedAllocation(EAllocationOption_t eOption);
    __declspec(dllimport) const char* EnsureTrailingSlash(char chSeparator);
    __declspec(dllimport) const char* ExtendPath(const char* pPath, char chSeparator);
    __declspec(dllimport) const char* ExtractFileBase(const char* pPath);
    __declspec(dllimport) const char* ExtractFileExtension(const char* pPath);
    __declspec(dllimport) const char* ExtractFilePath(const char* pPath);
    __declspec(dllimport) const char* ExtractFirstDir(const char* pPath);
    __declspec(dllimport) const char* FixSlashes(char chSeparator);
    __declspec(dllimport) const char* FixupPathName();
    __declspec(dllimport) int Format(const char* pFormat, ...);
    __declspec(dllimport) char* GetInsertPtr(int nIndex, int nChars, bool bIgnoreAlignment = false, int* pNewCapacity = nullptr);
    __declspec(dllimport) char* GetReplacePtr(int nIndex, int nOldChars, int nNewChars, bool bIgnoreAlignment = false, int* pNewCapacity = nullptr);
    __declspec(dllimport) const char* Insert(int nIndex, const char* pBuf, int nCount = -1, bool bIgnoreAlignment = false);
    __declspec(dllimport) const char* MakeAbsolutePath(const char* pPath, const char* pStartingDir);
    __declspec(dllimport) const char* MakeRelativePath(const char* pFullPath, const char* pDirectory);
    __declspec(dllimport) void Purge(int nAllocatedBytesToPreserve = 0);
    __declspec(dllimport) char* Relinquish(EAllocationOption_t eOption);
    __declspec(dllimport) const char* RemoveAt(int nIndex, int nChars);
    __declspec(dllimport) const char* RemoveAtUTF8(int nByteIndex, int nCharacters);
    __declspec(dllimport) const char* RemoveDotSlashes(char chSeparator);
    __declspec(dllimport) const char* RemoveFilePath();
    __declspec(dllimport) const char* RemoveFirstDir(CBufferString* pRemovedDir = nullptr);
    __declspec(dllimport) bool RemovePartialUTF8Tail(bool bStripWhitespace);
    __declspec(dllimport) const char* RemoveTailUTF8(int nIndex);
    __declspec(dllimport) const char* RemoveToFileBase();
    __declspec(dllimport) int Replace(char chFrom, char chTo);
    __declspec(dllimport) int Replace(const char* pMatch, const char* pReplace, bool bDontUseStrStr = false);
    __declspec(dllimport) const char* ReplaceAt(int nIndex, int nOldChars, const char* pData, int nDataLen = -1, bool bIgnoreAlignment = false);
    __declspec(dllimport) const char* ReplaceAt(int nIndex, const char* pData, int nDataLen = -1, bool bIgnoreAlignment = false);
    __declspec(dllimport) const char* ReverseChars(int nIndex, int nChars);
    __declspec(dllimport) const char* SetExtension(const char* pExtension);
    __declspec(dllimport) char* SetLength(int nLen, bool bIgnoreAlignment = false, int* pNewCapacity = nullptr);
    __declspec(dllimport) void SetPtr(char* pBuf, int nBufferChars, int nOldLength, bool bHeapAllocated, bool bIsStackBuffer);
    __declspec(dllimport) const char* ShortenPath();
    __declspec(dllimport) const char* StrAppendFormat(const char* pFormat, ...);
    __declspec(dllimport) const char* StrFormat(const char* pFormat, ...);
    __declspec(dllimport) const char* StripExtension();
    __declspec(dllimport) const char* StripTrailingSlash();
    __declspec(dllimport) void Swap(CBufferString& other);
    __declspec(dllimport) void ToLowerFast(int nStart);
    __declspec(dllimport) void ToUpperFast(int nStart);
    __declspec(dllimport) const char* Trim(const char* pTrimChars = nullptr);
    __declspec(dllimport) const char* TrimHead(const char* pTrimChars = nullptr);
    __declspec(dllimport) const char* TrimTail(const char* pTrimChars = nullptr);
    __declspec(dllimport) int UnicodeCaseConvert(int nFlags, EStringConvertErrorPolicy eErrorPolicy);

protected:
    __declspec(dllimport) static int GetAllocChars(int nSize, int nCurrentSize); // src: ?GetAllocChars@CBufferString@@KAHHH@Z

    int m_nLength;             // +0x00 (low 30 bits = length)
    uint32_t m_nAllocatedSize; // +0x04 (low 30 bits = capacity, bit 30 = stack buffer, bit 31 = heap allowed)
    union {
        char* m_pString;       // +0x08
        char m_szString[8];    // +0x08 (first bytes of the in-place buffer)
    };
};
static_assert(sizeof(CBufferString) == 0x10, "CBufferString size mismatch");
