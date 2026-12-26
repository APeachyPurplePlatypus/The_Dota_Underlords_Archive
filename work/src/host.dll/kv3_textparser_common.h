#pragma once
// src: host.dll:0x2858f0..0x289276 (Source 2 Tier1 CKV3TextParser, CKV3TextParserV2, CUtlTextParser, CParserToken, KeyValues3 layouts; verified across host.dll, server.dll, client.dll)

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc.h"

void* operator new(size_t nSize);

struct KV3ID_t;
struct CKV3FormatInfo;
struct KeyValues3;
class CUtlString;

extern "C" {
__declspec(dllimport) bool Plat_UUIDFromString(KV3ID_t* pOut, const char* pszStr);
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) int V_atoi(const char* pszStr);
__declspec(dllimport) double V_atofloat64(const char* pszStr);
__declspec(dllimport) int V_UTF16ToUTF8(const uint16_t* pUnicode, char* pUTF8, int nUTF8Bytes, int nConvFlags);
__declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszStr, bool bCaseSensitive, bool bStore);
}

int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMemory, bool bWasAllocated, size_t nNewSizeBytes, size_t nOldSizeBytes);
uint32_t MurmurHash2(const char* pszStr, uint32_t nSeed);
bool ConvertKV3Format(KeyValues3* pRoot, const CKV3FormatInfo* pSrcFmt, const CKV3FormatInfo* pDstFmt, CUtlString* pErr);
uint16_t LookupKV3FlagByName(const char* pszName);

template <class T, class I = int>
class CUtlMemory {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    ~CUtlMemory() { Purge(); }

    bool IsExternallyAllocated() const { return (m_nGrowSize & EXTERNAL_FLAGS) != 0; }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    void Grow(int num = 1) {
        if (m_nGrowSize & EXTERNAL_BUFFER_MARKER) {
            return;
        }
        int nAllocationRequested = m_nAllocationCount + num;
        int nNewAllocationCount = UtlMemory_CalcNewAllocationCount(
            m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(T));
        if (nNewAllocationCount < nAllocationRequested) {
            if (nNewAllocationCount == 0 && nAllocationRequested <= -1) {
                nNewAllocationCount = nNewAllocationCount - 1;
            } else {
                while (nNewAllocationCount < nAllocationRequested) {
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
                }
            }
        }
        m_pMemory = (T*)UtlMemory_Realloc(
            m_pMemory, !IsExternallyAllocated(),
            (size_t)nNewAllocationCount * sizeof(T),
            (size_t)m_nAllocationCount * sizeof(T));
        if (IsExternallyAllocated()) {
            m_nGrowSize &= GROW_MASK;
        }
        m_nAllocationCount = nNewAllocationCount;
    }
};

template <class T, int MAX_SIZE>
class CUtlMemoryFixedGrowable : public CUtlMemory<T> {
public:
    alignas(T) uint8_t m_pFixedMemory[MAX_SIZE * sizeof(T)];
};

template <class T, class A = CUtlMemory<T>>
class CUtlVector {
public:
    int m_Size;
    A m_Memory;

    CUtlVector() : m_Size(0) {
        m_Memory.m_pMemory = nullptr;
        m_Memory.m_nAllocationCount = 0;
        m_Memory.m_nGrowSize = 0;
    }
    ~CUtlVector() { Purge(); }

    void RemoveAll() {
        for (int i = m_Size; --i >= 0;) {
            m_Memory.m_pMemory[i].~T();
        }
        m_Size = 0;
    }

    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }

    int AddToTail() {
        int elem = m_Size;
        if (elem == m_Memory.m_nAllocationCount) {
            m_Memory.Grow(1);
        }
        ++m_Size;
        new (&m_Memory.m_pMemory[elem]) T();
        return elem;
    }

    T& operator[](int i) { return m_Memory.m_pMemory[i]; }
};

template <class T, int MAX_SIZE>
class CUtlVectorFixedGrowable : public CUtlVector<T, CUtlMemoryFixedGrowable<T, MAX_SIZE>> {
};

struct CUtlBuffer {
    CUtlMemory<uint8_t> m_Memory;
    int m_nGet;
    int m_nPut;
    uint8_t m_nError;
    uint8_t m_nFlags;
    uint8_t m_nReserved;
    uint8_t m_nAlignmentByte;
    int m_nTab;
    int m_nMaxPut;
    int m_nOffset;
    void* m_pGetOverflowFunc;
    void* m_pPutOverflowFunc;
    int m_nByteswapFlags;
    int m_nBufferFlags;

    CUtlBuffer(const void* pBuffer, int nSize, int nFlags);
    ~CUtlBuffer() {}
    void AssumeMemory(void* pMemory, int nSize, int nInitialPut, int nFlags);
};

class CUtlString {
public:
    char* m_pString;

    CUtlString() : m_pString(nullptr) {}
    ~CUtlString() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pszVal);
    CUtlString& operator=(const char* pszVal);    // host.dll 0x2a1c70 / client.dll 0xbf6550 / server.dll 0xbdc7b0
    void Append(const char* pszVal);
    CUtlString& operator+=(const char* pszVal);   // server.dll 0xbdcc10 / client.dll 0xbf6a50 (recorded ??YCUtlString@@QEAAAEAV0@PEBD@Z)
    void Purge();
    bool IsEqual_FastCaseInsensitive(const char* pszOther) const;
};

struct CFmtStrN256 {
    virtual void InitQuietTruncation() {}
    bool m_bQuietTruncation;
    char m_szBuf[256];
    int m_nLength;

    CFmtStrN256(const char* pszFormat, ...);
    const char* Access() const { return m_szBuf; }
};

struct CBufferString {
    int m_nLength;
    int m_nAllocatedSize;
    union {
        char* m_pString;
        char m_szFixedString[128];
    };

    __declspec(dllimport) void Purge(int nNewCapacity = 0);

    CBufferString() : m_nLength(0), m_nAllocatedSize(0xC0000080) {
        m_pString = nullptr;
    }
    ~CBufferString() {
        Purge(0);
    }
    const char* Get() const {
        if (m_nAllocatedSize & 0x40000000) {
            return m_szFixedString;
        }
        return (m_nAllocatedSize & 0x3FFFFFFF) > 0 ? m_pString : "";
    }
};

struct CParserToken {
    void* m_pOwner;
    const char* m_pBuf;
    const char* m_pStart;
    int m_nLength;
    int m_nLine;
    int m_nFlags;
    int m_nTokenType;

    CParserToken();
    ~CParserToken();
    const char* GetString();
    bool IsInteger();
    bool IsBool();
    bool IsEqual(const char* pszOther, bool bCaseSensitive);
    bool IsIdentifier(bool bAllowDash, bool bAllowDot);
    bool IsFloat();
    bool IsQuotedString();
    void UnescapeString(CBufferString* pOut);
    void ReleaseString();
    int GetLine();
};

struct CParserContextFrame {
    CUtlString m_sName;
    int m_nLine;
};

struct CUtlTextParser {
    uint8_t m_CharDelimiters[256]; // 256-byte ASCII delimiter lookup table initialized by SetDelimiters()
    CUtlBuffer* m_pBuffer;
    CUtlVectorFixedGrowable<CParserToken, 8> m_vecPeekTokens;
    CParserToken m_LastToken;
    int m_nCurrentLine;
    CUtlString m_sDebugName;
    CUtlVector<CParserContextFrame> m_vecContextStack;
    bool m_bSkipComments;
    bool m_bAllowStrings;
    bool m_bAllowEscape;
    bool m_bTrackLines;
    CUtlBuffer m_ScratchBuffer;

    CUtlTextParser(CUtlBuffer* pBuf, const char* pszDebugName);
    ~CUtlTextParser();
    void SetDelimiters(const char* pszDelims);
    void Reset();
    bool PeekToken(int nOffset, const char* pszToken, bool bCaseSensitive);
    bool ConsumeToken(const char* pszToken, bool bCaseSensitive);
    bool ReadIdentifier(CParserToken* pOut);
    bool ReadToken(CParserToken* pOut);
    bool PeekTokenText(int nOffset, CParserToken* pOut);
    bool PeekIsIdentifier(int nOffset);
    int GetCurrentLine();
};

struct KV3ID_t {
    uint64_t m_nLow;
    uint64_t m_nHigh;

    bool operator==(const KV3ID_t& other) const {
        return memcmp(this, &other, sizeof(KV3ID_t)) == 0;
    }
    bool operator!=(const KV3ID_t& other) const {
        return memcmp(this, &other, sizeof(KV3ID_t)) != 0;
    }
};

struct CKV3FormatInfo {
    const char* m_pszName;
    KV3ID_t m_ID;
};

extern const KV3ID_t g_KV3EncodingText;
extern const KV3ID_t g_KV3EncodingTextV2;
extern const KV3ID_t g_KV3FormatGeneric;
extern const CKV3FormatInfo g_KV3DefaultFormat;
extern const CKV3FormatInfo g_KV3EncodingV2Text;
extern const KV3ID_t g_KV3IDInvalid;
extern const char* g_pszUnnamedRootMember;
extern bool g_bTrackStringTokens;
extern bool g_bAllowUnresolvedBackRefs;

struct CKV3MemberName {
    uint32_t m_nHash;
    const char* m_pszName;

    CKV3MemberName(const char* pszName) {
        m_nHash = 0;
        if (pszName && pszName[0]) {
            m_nHash = MurmurHash2(pszName, 0x31415926u);
            if (g_bTrackStringTokens) {
                RegisterStringToken(m_nHash, pszName, false, true);
            }
        }
        m_pszName = pszName;
    }
};

struct KeyValues3 {
    uint64_t m_bStandalone : 1;
    uint64_t m_bHasPackedData : 1;
    uint64_t m_nTypeEx : 8;
    uint64_t m_nSubType : 8;
    uint64_t m_nFlags : 8;
    uint64_t m_nClusterIndex : 6;
    uint64_t m_nHigh : 32;
    union {
        uint64_t m_nValue;
        bool m_bValue;
        int64_t m_nInt64;
        double m_flDouble;
    };

    void ChangeType(uint8_t nTypeEx);
    bool HasMetaData();
    void SetSourceFileAndLine(const char* pszFile, int nLine);
    void SetBool(bool bVal);
    void SetFlag(uint16_t nFlag, bool bEnable);
    KeyValues3* FindOrCreateMember(const CKV3MemberName& name, bool bExternal);
    void RemoveMember(KeyValues3* pMember);
    void MoveFrom(KeyValues3* pSrc);
    void SetString(const char* pszVal);
};

struct CKV3ParsedBlock {
    CUtlString m_sName;
    KeyValues3* m_pValue;
    bool m_bResolved;
    CKV3ParsedBlock() : m_pValue(nullptr), m_bResolved(false) {}
};

struct CKV3BackRef {
    CUtlString m_sName;
    KeyValues3* m_pTarget;
    CKV3BackRef() {}
};

class CKV3TextParser {
public:
    bool m_bSuccess;
    CUtlTextParser m_Lexer;
    bool m_bIsV2;
    KeyValues3* m_pRoot;
    CUtlString* m_pError;
    CUtlBuffer* m_pBuffer;
    CUtlVector<CKV3ParsedBlock> m_vecBlocks;
    CUtlVector<CKV3BackRef> m_vecBackRefs;

    CKV3TextParser(KeyValues3* pRoot, CUtlString* pError, CUtlBuffer* pBuf, const char* pszDebugName)
        : m_Lexer(pBuf, pszDebugName) {
        m_Lexer.SetDelimiters("{}[]()=&, \t\n'\"*;");
        m_bIsV2 = true;
        m_pBuffer = pBuf;
        m_pRoot = pRoot;
        m_pError = pError;
        m_bSuccess = true;
    }

    ~CKV3TextParser();

    void SetError(const char* pszText);
    void Error(const char* pszMsg);
    bool ParseHeader();
    bool ParseLiteral(KeyValues3* pTarget);
    bool ParseArray(KeyValues3* pTarget);
    bool ParseRef(KeyValues3* pTarget);
    bool ParseMemberValue(KeyValues3* pTarget);
    bool ParseValue(KeyValues3* pTarget, CKV3ParsedBlock* pBlock);
    bool FinalizeBlocks();
    bool Parse();
};

class CKV3TextParserV2 {
public:
    bool m_bSuccess;
    CUtlTextParser m_Lexer;
    KeyValues3* m_pRoot;
    CUtlString* m_pError;
    CUtlBuffer* m_pBuffer;
    KV3ID_t m_FormatID;
    CUtlString m_sFormatName;

    void SetError(const char* pszText);
    void Error(const char* pszMsg);
    bool Parse(bool bSkipHeader);
    bool ParseArray(KeyValues3* pTarget);
    bool ParseBinaryBlob(KeyValues3* pTarget);
    bool ParseTable(KeyValues3* pTarget);
    bool ParseLiteral(KeyValues3* pTarget);
    bool ParseValue(KeyValues3* pTarget);
};

static_assert(sizeof(CUtlMemory<uint8_t>) == 0x10, "CUtlMemory size");
static_assert(sizeof(CUtlVector<CParserContextFrame>) == 0x18, "CUtlVector size");
static_assert(sizeof(CUtlBuffer) == 0x40, "CUtlBuffer size");
static_assert(sizeof(CParserToken) == 0x28, "CParserToken size");
static_assert(offsetof(CUtlTextParser, m_LastToken) == 0x260, "CUtlTextParser::m_LastToken");
static_assert(offsetof(CUtlTextParser, m_sDebugName) == 0x290, "CUtlTextParser::m_sDebugName");
static_assert(offsetof(CUtlTextParser, m_vecContextStack) == 0x298, "CUtlTextParser::m_vecContextStack");
static_assert(offsetof(CUtlTextParser, m_ScratchBuffer) == 0x2B8, "CUtlTextParser::m_ScratchBuffer");
static_assert(sizeof(CUtlTextParser) == 0x2F8, "CUtlTextParser size");
static_assert(offsetof(CKV3TextParser, m_pRoot) == 0x308, "CKV3TextParser::m_pRoot");
static_assert(offsetof(CKV3TextParser, m_vecBlocks) == 0x320, "CKV3TextParser::m_vecBlocks");
static_assert(offsetof(CKV3TextParser, m_vecBackRefs) == 0x338, "CKV3TextParser::m_vecBackRefs");
static_assert(sizeof(CKV3TextParser) == 0x350, "CKV3TextParser size");
static_assert(offsetof(CKV3TextParserV2, m_pRoot) == 0x300, "CKV3TextParserV2::m_pRoot");
static_assert(offsetof(CKV3TextParserV2, m_pError) == 0x308, "CKV3TextParserV2::m_pError");
static_assert(offsetof(CKV3TextParserV2, m_FormatID) == 0x318, "CKV3TextParserV2::m_FormatID");
static_assert(offsetof(CKV3TextParserV2, m_sFormatName) == 0x328, "CKV3TextParserV2::m_sFormatName");
static_assert(sizeof(CKV3TextParserV2) == 0x330, "CKV3TextParserV2 size");
