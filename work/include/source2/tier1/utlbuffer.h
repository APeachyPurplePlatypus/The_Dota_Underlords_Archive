#pragma once
// src: public/tier1/utlbuffer.h + public/tier1/byteswap.h (Source SDK shape), str
//      "C:\buildworker\dac_rel_win64\build\src\tier1\utlbuffer.cpp" (client.dll 0xc12123 / server.dll 0xbecc73),
//      RTTI .?AVCUtlBuffer@@ (class). Layout verified in all three modules (sizeof 0x40).
//      Out-of-line members of tier1/utlbuffer.cpp: host.dll 0x2a0290..0x2a1840, server.dll 0xbeaaf0..0xbecd00,
//      client.dll 0xc10180..0xc12220 (work/src/tus/tier1_utlbuffer.cpp). The linker kept them in name order,
//      which is how the unnamed ones were placed (see the guess: notes below).
// Integration rewrite by i5 (2026-11-28, work/notes/shared-header-changes.md): one CUtlBuffer in SDK form.
//  - CheckPut / CheckGet / CheckPeekGet / CheckArbitraryPeekGet / AddNullTermination / OnGetOverflow /
//    OnPutOverflow are out of line (defined in utlbuffer.cpp, inlined there only), as in the SDK; the shipped
//    game-side copies call client 0xc10570 / server 0xbeaee0 (CheckPut) and 0xc10510 / 0xbeae80 (CheckGet).
//  - GetOverflow / PutOverflow are the default handlers stored by the constructors (host 0x1bdf50 / 0x2a1560),
//    OnGetOverflow / OnPutOverflow dispatch through m_GetOverflowFunc / m_PutOverflowFunc (SDK naming).
//  - Every member stays public: the SDK's protected section would change the mangled name (QEAA -> IEAA) of
//    every recorded CUtlBuffer row. Member variables keep the shared header's m_n* names for the same reason.
//  - Header-inline SDK members whose shipped standalone COMDAT copies are recorded from
//    work/src/tus/tier1_utlbuffer_inl.cpp (GetUnsignedChar, GetInt, GetInt64, GetUnsignedInt, GetUnsignedInt64,
//    GetFloat, GetDouble, PutChar, PutPtr) are declared here and defined in that TU; the ones the shipped code
//    inlines (GetChar, PutTabs, WasLastCharacterCR, the Get/Put type templates) keep their bodies here.

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "utlmemory.h"
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../tier0_memalloc.h"

extern "C" {
__declspec(dllimport) double V_strtod(const char* pStr, char** ppOutEnd);                   // src: imp:tier0.dll!V_strtod
__declspec(dllimport) int64_t V_strtoi64(const char* pStr, char** ppOutEnd, int nRadix);    // src: imp:tier0.dll!V_strtoi64
__declspec(dllimport) uint64_t V_strtoui64(const char* pStr, char** ppOutEnd, int nRadix);  // src: imp:tier0.dll!V_strtoui64
__declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count);            // src: imp:tier0.dll!_V_strncmp
__declspec(dllimport) int V_vsnprintf(char* pDest, int destLen, const char* pFormat, va_list params); // src: imp:tier0.dll!V_vsnprintf
__declspec(dllimport) void CMemAllocSystemInitialize();                                     // src: imp:tier0.dll!CMemAllocSystemInitialize
}

struct characterset_t;

// src: public/tier1/utlbuffer.h (verified in host.dll:0x2a0bd0, 0x2a0d80)
class CUtlCharConversion {
public:
    virtual char FindConversion(const char* pString, int* pLength);

    char m_nEscapeChar;         // +0x08
    const char* m_pDelimiter;   // +0x10
    int m_nDelimiterLength;     // +0x18
    int m_nCount;               // +0x1C
    int m_nMaxConversionLength; // +0x20

    char GetEscapeChar() const { return m_nEscapeChar; }
    const char* GetDelimiter() const { return m_pDelimiter; }
    int GetDelimiterLength() const { return m_nDelimiterLength; }
    int MaxConversionLength() const { return m_nMaxConversionLength; }
};

// The whitespace test the shipped EatWhiteSpace / PeekWhiteSpace / PeekStringLength inline (strtools V_isspace form).
inline bool UtlBuffer_IsWhitespace(unsigned char c) {
    switch (c) {
    case ' ':
    case '\t':
    case '\n':
    case '\r':
    case '\v':
    case '\f':
        return true;
    default:
        return false;
    }
}

// src: public/tier1/byteswap.h (verified in host.dll:0x289280 CUtlBuffer::GetDouble, server.dll:0xa55820
//      CUtlBuffer::GetFloat, the PutTypeBin<T> / GetTypeBin<T> copies listed in work/src/tus/tier1_utlbuffer_inl.cpp)
class CByteswap {
public:
    CByteswap() {
        // Default behavior sets the target endian to match the machine native endian (no swap).
        SetTargetBigEndian(IsMachineBigEndian());
    }

    void SetTargetBigEndian(bool bigEndian) {
        m_bBigEndian = bigEndian;
        m_bSwapBytes = IsMachineBigEndian() != bigEndian;
    }
    void ActivateByteSwapping(bool bActivate) { SetTargetBigEndian(IsMachineBigEndian() != bActivate); }
    bool IsSwappingBytes() const { return m_bSwapBytes != 0; }
    bool IsTargetBigEndian() const { return m_bBigEndian != 0; }

    static bool IsMachineBigEndian() {
        short nIsBigEndian = 1;
        // if we are big endian, the first byte will be a 0, if little endian, it will be a one.
        return (bool)(0 == *(char*)&nIsBigEndian);
    }

    template <typename T>
    static void LowLevelByteSwap(T* output, T* input) {
        T temp = *output;
        for (int i = 0; i < sizeof(T); i++) {
            ((unsigned char*)&temp)[i] = ((unsigned char*)input)[sizeof(T) - (i + 1)];
        }
        memcpy(output, &temp, sizeof(T));
    }

    template <typename T>
    void SwapBufferToTargetEndian(T* outputBuffer, T* inputBuffer = NULL, int count = 1) {
        // Fail gracefully in release:
        if (count <= 0 || !outputBuffer)
            return;

        // Optimization for the case when we are swapping in place.
        if (inputBuffer == NULL) {
            inputBuffer = outputBuffer;
        }

        // Swap everything in the buffer:
        if (!m_bSwapBytes || (sizeof(T) == 1)) {
            // If we were just going to swap in place then return.
            if (!inputBuffer)
                return;

            // Otherwise copy the inputBuffer to the outputBuffer:
            if (outputBuffer != inputBuffer)
                memcpy(outputBuffer, inputBuffer, count * sizeof(T));
            return;
        }

        for (int i = 0; i < count; i++) {
            LowLevelByteSwap(&outputBuffer[i], &inputBuffer[i]);
        }
    }

    unsigned int m_bSwapBytes : 1; // +0x00 bit 0
    unsigned int m_bBigEndian : 1; // +0x00 bit 1
};
static_assert(sizeof(CByteswap) == 0x04, "CByteswap size mismatch");

// Format strings used by PutType<T> in text mode (str "%hd" client.dll 0xcadbd0, "%hu" 0xcadbd4, "%d" 0xd04c28,
// "%u" 0xd04c2c, "%f" 0xd78ad0).
template <typename T> inline const char* GetFmtStr(int nRadix = 10, bool bPrint = true) { return ""; }
template <> inline const char* GetFmtStr<short>(int nRadix, bool bPrint) { return "%hd"; }
template <> inline const char* GetFmtStr<unsigned short>(int nRadix, bool bPrint) { return nRadix == 16 ? "%hx" : "%hu"; }
template <> inline const char* GetFmtStr<int>(int nRadix, bool bPrint) { return "%d"; }
template <> inline const char* GetFmtStr<unsigned int>(int nRadix, bool bPrint) { return nRadix == 16 ? "%x" : "%u"; }
template <> inline const char* GetFmtStr<int64_t>(int nRadix, bool bPrint) { return "%lld"; }
template <> inline const char* GetFmtStr<float>(int nRadix, bool bPrint) { return "%f"; }
template <> inline const char* GetFmtStr<double>(int nRadix, bool bPrint) { return bPrint ? "%.15lf" : "%lf"; }

// src: public/tier1/utlbuffer.h (verified sizeof 0x40 across host.dll, server.dll, client.dll)
class CUtlBuffer {
public:
    enum SeekType_t {
        SEEK_HEAD = 0,
        SEEK_CURRENT,
        SEEK_TAIL
    };

    // flags
    enum BufferFlags_t {
        TEXT_BUFFER = 0x1,        // Describes how get + put work (as strings, or binary)
        EXTERNAL_GROWABLE = 0x2,  // External buffers switch to reallocatable memory on a put overflow
        CONTAINS_CRLF = 0x4,      // For text buffers only, does this contain \n or \n\r?
        READ_ONLY = 0x8,          // For external buffers; prevents null termination from happening.
        AUTO_TABS_DISABLED = 0x10 // Used to disable/enable push/pop tabs
    };

    // Overflow functions when a get or put overflows
    typedef bool (CUtlBuffer::*UtlBufferOverflowFunc_t)(int nSize);

    // Constructors for growable + external buffers for serialization/unserialization
    CUtlBuffer(int growSize = 0, int initSize = 0, int nFlags = 0); // src: host.dll:0x2a0290
    CUtlBuffer(const void* pBuffer, int size, int nFlags = 0);      // src: host.dll:0x2a0370
    // This one isn't actually defined so that we catch constructors that are trying to pass a bool in as the third param.
    CUtlBuffer(const void* pBuffer, int size, bool crap);

#ifdef SOURCE2_TIER1_LEGACY_CONTAINERS
    // Only for the sources still on tier1/legacy/utlmemory.h (its CUtlMemory has no destructor); see
    // work/notes/legacy-header-users.md. The public SDK class declares no destructor: m_Memory frees itself.
    ~CUtlBuffer() {
        if ((m_Memory.m_nGrowSize & CUtlMemory<uint8_t>::EXTERNAL_FLAGS) == 0) {
            if (m_Memory.m_pMemory) {
                g_pMemAlloc->Free(m_Memory.m_pMemory);
            }
        }
    }
#endif

    unsigned char GetFlags() const { return m_nFlags; }

    // NOTE: This will assert if you attempt to recast it in a way that
    // is not compatible. The only valid conversion is binary-> text w/CRLF
    void SetBufferType(bool bIsText, bool bContainsCRLF);

    // Makes sure we've got at least this much memory
    void EnsureCapacity(int num); // src: host.dll:0x2a0a60

    // Attaches the buffer to external memory....
    void SetExternalBuffer(void* pMemory, int nSize, int nInitialPut, int nFlags = 0); // src: client.dll:0xc11f20
    bool IsExternallyAllocated() const { return m_Memory.IsExternallyAllocated(); }
    // Takes ownership of the passed memory, including freeing it when this buffer is destroyed.
    void AssumeMemory(void* pMemory, int nSize, int nInitialPut, int nFlags = 0); // src: host.dll:0x2a0490

    // copies data from another buffer
    void CopyBuffer(const CUtlBuffer& buffer);
    void CopyBuffer(const void* pubData, int cubData);

    void Swap(CUtlBuffer& buf);
    void Swap(CUtlMemory<uint8_t>& mem);

    // Controls endian-ness of binary utlbufs - default matches the current platform
    void ActivateByteSwapping(bool bActivate) { m_Byteswap.ActivateByteSwapping(bActivate); }
    void SetBigEndian(bool bigEndian) { m_Byteswap.SetTargetBigEndian(bigEndian); }
    bool IsBigEndian() { return m_Byteswap.IsTargetBigEndian(); }

    // Resets the buffer; but doesn't free memory
    void Clear() {
        m_nGet = 0;
        m_nPut = 0;
        m_nError = 0;
        m_nOffset = 0;
        m_nMaxPut = -1;
        AddNullTermination();
    }

    // Clears out the buffer; frees memory
    void Purge();

    // Read stuff out.
    // Binary mode: it'll just read the bits directly in, and characters will be
    //      read for strings until a null character is reached.
    // Text mode: it'll parse the file, turning text #s into real numbers.
    //      GetString will read a string until a space is reached
    char GetChar() {
        char c;
        GetTypeBin(c);
        return c;
    }
    unsigned char GetUnsignedChar(); // src: host.dll:0x289650
    short GetShort();
    unsigned short GetUnsignedShort();
    int GetInt();                    // src: host.dll:0x289510
    int64_t GetInt64();              // src: host.dll:0x2893b0
    unsigned int GetIntHex();
    unsigned int GetUnsignedInt();   // src: host.dll:0x289860
    uint64_t GetUnsignedInt64();     // src: host.dll:0x289700
    float GetFloat();                // src: server.dll:0xa55820
    double GetDouble();              // src: host.dll:0x289280
    void* GetPtr();
    template <size_t maxLenInChars> void GetString(char (&pString)[maxLenInChars]) {
        GetStringInternal(pString, maxLenInChars);
    }
    void GetStringManualCharCount(char* pString, int maxLenInChars) { GetStringInternal(pString, maxLenInChars); }
    bool Get(void* pMem, int size); // src: host.dll:0x2a0b20
    void GetLine(char* pLine, int nMaxChars = 0);

    // Used for getting objects that have a byteswap datadesc defined
    template <typename T> void GetObjects(T* dest, int count = 1);

    // This will get at least 1 byte and up to nSize bytes.
    // It will return the number of bytes actually read.
    int GetUpTo(void* pMem, int nSize);

    // This version of GetString converts \" to \\ and " to \, etc.
    // It also reads a " at the beginning and end of the string
    void GetDelimitedString(CUtlCharConversion* pConv, char* pString, int nMaxChars = 0); // src: host.dll:0x2a0d80
    char GetDelimitedChar(CUtlCharConversion* pConv);

    // This will return the # of characters of the string about to be read out
    // NOTE: The count will *include* the terminating 0!!
    // In binary mode, it's the number of characters until the next 0
    // In text mode, it's the number of characters until the next space.
    int PeekStringLength(); // src: host.dll:0x2a1110

    // This version of PeekStringLength converts \" to \\ and " to \, etc.
    int PeekDelimitedStringLength(CUtlCharConversion* pConv, bool bActualSize = true);

    // Just like scanf, but doesn't work in binary mode
    int Scanf(const char* pFmt, ...);
    int VaScanf(const char* pFmt, va_list list);

    // Eats white space, advances Get index
    void EatWhiteSpace(); // src: host.dll:0x2a0980

    // Eats C++ style comments
    bool EatCPPComment(); // src: host.dll:0x2a0860
    // guess: name. Eats a C style /* */ comment, counting the newlines it skips (client.dll 0xc105f0, sorted
    // between CheckPut and EatCPPComment).
    bool EatCComment(int* pLineCount = NULL);

    // (For text buffers only)
    // Parse a token from the buffer:
    // Grab all text that lies between a starting delimiter + ending delimiter
    // (skipping whitespace that leads + trails both delimiters).
    bool ParseToken(const char* pStartingDelim, const char* pEndingDelim, char* pString, int nMaxLen);

    // Advance the get index until after the particular string is found
    bool GetToken(const char* pToken);

    // Parses the next token, given a set of character breaks to stop at
    int ParseToken(characterset_t* pBreaks, char* pTokenBuf, int nMaxLen, bool bParseComments = true);

    // Write stuff in
    // Binary mode: it'll just write the bits directly in, and strings will be
    //      written with a null terminating character
    // Text mode: it'll convert the numbers to text versions
    //      PutString will not write a terminating character
    void PutChar(char c); // src: client.dll:0x5b7690
    void PutUnsignedChar(unsigned char uc);
    void PutUint64(uint64_t ub) { PutTypeBin(ub); }
    void PutInt16(int16_t s16) { PutType(s16); }
    void PutShort(short s) { PutType(s); }
    void PutUnsignedShort(unsigned short us) { PutType(us); }
    void PutInt(int i) { PutType(i); }
    void PutInt64(int64_t i) { PutType(i); }
    void PutUnsignedInt(unsigned int u) { PutType(u); }
    void PutFloat(float f) { PutType(f); }
    void PutDouble(double d) { PutType(d); }
    void PutPtr(void* p); // src: client.dll:0xc01a30 (Writes the pointer, not the pointed to)
    void PutString(const char* pString); // src: client.dll:0xc11cb0
    void Put(const void* pMem, int size); // src: host.dll:0x2a1470

    // Used for putting objects that have a byteswap datadesc defined
    template <typename T> void PutObjects(T* src, int count = 1);

    // This version of PutString converts \ to \\ and " to \", etc.
    // It also places " at the beginning and end of the string
    void PutDelimitedString(CUtlCharConversion* pConv, const char* pString);
    void PutDelimitedChar(CUtlCharConversion* pConv, char c);

    // Just like printf, writes a terminating zero in binary mode
    void Printf(const char* pFmt, ...);              // src: client.dll:0xc11760
    void VaPrintf(const char* pFmt, va_list list);  // src: client.dll:0xc12000

    // What am I writing (put)/reading (get)?
    void* PeekPut(int offset = 0) { return &m_Memory[m_nPut - m_nOffset + offset]; }
    const void* PeekGet(int offset = 0) const { return &m_Memory[m_nGet - m_nOffset + offset]; }
    const void* PeekGet(int nMaxSize, int nOffset); // src: host.dll:0x2a1080

    // Where am I writing (put)/reading (get)?
    int TellPut() const { return m_nPut; }
    int TellGet() const { return m_nGet; }

    // What's the most I've ever written?
    int TellMaxPut() const { return m_nMaxPut; }

    // How many bytes remain to be read?
    // NOTE: This is not accurate for streaming text files; it overshoots
    int GetBytesRemaining() const { return m_nMaxPut - m_nGet; }

    // Change where I'm writing (put)/reading (get)
    void SeekPut(SeekType_t type, int offset); // src: host.dll:0x2a16f0
    void SeekGet(SeekType_t type, int offset);

    // Buffer base
    const void* Base() const { return m_Memory.Base(); }
    void* Base() { return m_Memory.Base(); }

    // memory allocation size, does *not* reflect size written or read,
    //  use TellPut or TellGet for that
    int Size() const { return m_Memory.NumAllocated(); }

    // Am I a text buffer?
    bool IsText() const { return (m_nFlags & TEXT_BUFFER) != 0; }

    // Can I grow if I'm externally allocated?
    bool IsGrowable() const { return (m_nFlags & EXTERNAL_GROWABLE) != 0; }

    // Am I valid? (overflow or underflow error), Once invalid it stays invalid
    bool IsValid() const { return m_nError == 0; }

    // Do I contain carriage return/linefeeds?
    bool ContainsCRLF() const { return IsText() && ((m_nFlags & CONTAINS_CRLF) != 0); }

    // Am I read-only
    bool IsReadOnly() const { return (m_nFlags & READ_ONLY) != 0; }

    // Converts a buffer from a CRLF buffer to a CR buffer (and back)
    bool ConvertCRLF(CUtlBuffer& outBuf);

    // Push/pop pretty-printing tabs
    void PushTab() { ++m_nTab; }
    void PopTab() {
        if (--m_nTab < 0) {
            m_nTab = 0;
        }
    }

    // Temporarily disables pretty print
    void EnableTabs(bool bEnable) {
        if (bEnable) {
            m_nFlags &= ~AUTO_TABS_DISABLED;
        } else {
            m_nFlags |= AUTO_TABS_DISABLED;
        }
    }

    // ---- protected in the SDK (see the header note) ----
    // error flags
    enum {
        PUT_OVERFLOW = 0x1,
        GET_OVERFLOW = 0x2,
        MAX_ERROR_FLAG = GET_OVERFLOW
    };

    void SetOverflowFuncs(UtlBufferOverflowFunc_t getFunc, UtlBufferOverflowFunc_t putFunc) {
        m_GetOverflowFunc = getFunc;
        m_PutOverflowFunc = putFunc;
    }

    bool OnPutOverflow(int nSize);
    bool OnGetOverflow(int nSize);

    // Checks if a get/put is ok
    bool CheckPut(int size); // src: client.dll:0xc10570, server.dll:0xbeaee0
    bool CheckGet(int size); // src: host.dll:0x2a0620

    void AddNullTermination(); // src: host.dll:0x2a0410

    // Methods to help with pretty-printing
    bool WasLastCharacterCR() {
        if (!IsText() || (TellPut() - m_nOffset == 0))
            return false;
        return (*(const char*)PeekPut(-1) == '\n');
    }
    void PutTabs() {
        int nTabCount = (m_nFlags & AUTO_TABS_DISABLED) ? 0 : m_nTab;
        for (int i = nTabCount; --i >= 0;) {
            PutTypeBin<char>('\t');
        }
    }

    // Help with delimited stuff
    char GetDelimitedCharInternal(CUtlCharConversion* pConv); // src: host.dll:0x2a0bd0
    void PutDelimitedCharInternal(CUtlCharConversion* pConv, char c);

    // Default overflow funcs
    bool PutOverflow(int nSize); // src: host.dll:0x2a1560
    bool GetOverflow(int nSize); // src: host.dll:0x1bdf50

    // Does the next bytes of the buffer match a pattern?
    bool PeekStringMatch(int nOffset, const char* pString, int nLen); // src: host.dll:0x2a12b0

    // Peek size of line to come, check memory bound
    int PeekLineLength();

    // How much whitespace should I skip?
    int PeekWhiteSpace(int nOffset); // src: host.dll:0x2a1350

    // Checks if a peek get is ok
    bool CheckPeekGet(int nOffset, int nSize);

    // Call this to peek arbitrarily long into memory. It doesn't fail unless
    // it can't read *anything* new
    bool CheckArbitraryPeekGet(int nOffset, int& nIncrement); // src: host.dll:0x2a0560

    // Source 2 keeps the int length of the shipped helper (GetString / GetStringManualCharCount forward here).
    void GetStringInternal(char* pString, int maxLenInChars); // src: host.dll:0x2a0f60

    template <typename T> void GetType(T& dest);
    template <typename T> void GetTypeBin(T& dest);
    template <typename T> bool GetTypeText(T& value, int nRadix = 10);
    template <typename T> void GetObject(T* src);

    template <typename T> void PutType(T src);
    template <typename T> void PutTypeBin(T src);
    template <typename T> void PutObject(T* src);

    CUtlMemory<uint8_t> m_Memory;               // +0x00
    int m_nGet;                                 // +0x10
    int m_nPut;                                 // +0x14

    uint8_t m_nError;                           // +0x18
    uint8_t m_nFlags;                           // +0x19 (BufferFlags_t)
    uint8_t m_nReserved;                        // +0x1A

    int m_nTab;                                 // +0x1C
    int m_nMaxPut;                              // +0x20
    int m_nOffset;                              // +0x24

    UtlBufferOverflowFunc_t m_GetOverflowFunc;  // +0x28
    UtlBufferOverflowFunc_t m_PutOverflowFunc;  // +0x30

    CByteswap m_Byteswap;                       // +0x38
};
static_assert(offsetof(CUtlBuffer, m_nGet) == 0x10, "CUtlBuffer::m_nGet offset mismatch");
static_assert(offsetof(CUtlBuffer, m_nFlags) == 0x19, "CUtlBuffer::m_nFlags offset mismatch");
static_assert(offsetof(CUtlBuffer, m_nTab) == 0x1C, "CUtlBuffer::m_nTab offset mismatch");
static_assert(offsetof(CUtlBuffer, m_nOffset) == 0x24, "CUtlBuffer::m_nOffset offset mismatch");
static_assert(offsetof(CUtlBuffer, m_PutOverflowFunc) == 0x30, "CUtlBuffer::m_PutOverflowFunc offset mismatch");
static_assert(offsetof(CUtlBuffer, m_Byteswap) == 0x38, "CUtlBuffer::m_Byteswap offset mismatch");
static_assert(sizeof(CUtlBuffer) == 0x40, "CUtlBuffer size mismatch");

// src: public SDK tier1/utlbuffer.h; expanded in client.dll 0x10cb60, 0x10cd40, 0x244290
inline void CUtlBuffer::Purge() {
    m_nGet = 0;
    m_nPut = 0;
    m_nOffset = 0;
    m_nMaxPut = 0;
    m_nError = 0;
    m_Memory.Purge();
}

// ---- Get / put type templates (public/tier1/utlbuffer.h; GetObject / PutObject need the datadesc byteswap
//      support of byteswap.h and are declared only) ----

template <typename T>
inline void CUtlBuffer::GetTypeBin(T& dest) {
    if (CheckGet(sizeof(T))) {
        if (!m_Byteswap.IsSwappingBytes() || (sizeof(T) == 1)) {
            dest = *(T*)PeekGet();
        } else {
            m_Byteswap.SwapBufferToTargetEndian<T>(&dest, (T*)PeekGet());
        }
        m_nGet += sizeof(T);
    } else {
        dest = 0;
    }
}

template <>
inline void CUtlBuffer::GetTypeBin<float>(float& dest) {
    if (CheckGet(sizeof(float))) {
        dest = *(const float*)PeekGet();
        if (m_Byteswap.IsSwappingBytes()) {
            m_Byteswap.LowLevelByteSwap<float>(&dest, &dest);
        }
        m_nGet += sizeof(float);
    } else {
        dest = 0;
    }
}

template <>
inline void CUtlBuffer::GetTypeBin<double>(double& dest) {
    if (CheckGet(sizeof(double))) {
        dest = *(const double*)PeekGet();
        if (m_Byteswap.IsSwappingBytes()) {
            m_Byteswap.LowLevelByteSwap<double>(&dest, &dest);
        }
        m_nGet += sizeof(double);
    } else {
        dest = 0;
    }
}

template <typename T>
inline T StringToNumber(char* pString, char** ppEnd, int nRadix) {
    *ppEnd = pString;
    return 0;
}
template <> inline int8_t StringToNumber(char* pString, char** ppEnd, int nRadix) { return (int8_t)V_strtoi64(pString, ppEnd, nRadix); }
template <> inline uint8_t StringToNumber(char* pString, char** ppEnd, int nRadix) { return (uint8_t)V_strtoui64(pString, ppEnd, nRadix); }
template <> inline int16_t StringToNumber(char* pString, char** ppEnd, int nRadix) { return (int16_t)V_strtoi64(pString, ppEnd, nRadix); }
template <> inline uint16_t StringToNumber(char* pString, char** ppEnd, int nRadix) { return (uint16_t)V_strtoui64(pString, ppEnd, nRadix); }
template <> inline int32_t StringToNumber(char* pString, char** ppEnd, int nRadix) { return (int32_t)V_strtoi64(pString, ppEnd, nRadix); }
template <> inline uint32_t StringToNumber(char* pString, char** ppEnd, int nRadix) { return (uint32_t)V_strtoui64(pString, ppEnd, nRadix); }
template <> inline int64_t StringToNumber(char* pString, char** ppEnd, int nRadix) { return V_strtoi64(pString, ppEnd, nRadix); }
template <> inline uint64_t StringToNumber(char* pString, char** ppEnd, int nRadix) { return V_strtoui64(pString, ppEnd, nRadix); }
template <> inline float StringToNumber(char* pString, char** ppEnd, int nRadix) { return (float)V_strtod(pString, ppEnd); }
template <> inline double StringToNumber(char* pString, char** ppEnd, int nRadix) { return V_strtod(pString, ppEnd); }

template <typename T>
inline bool CUtlBuffer::GetTypeText(T& value, int nRadix) {
    // NOTE: This is not bullet-proof; it assumes numbers are < 128 characters
    int nLength = 128;
    if (!CheckArbitraryPeekGet(0, nLength)) {
        value = 0;
        return false;
    }

    char* pStart = (char*)PeekGet();
    char* pEnd = pStart;
    value = StringToNumber<T>(pStart, &pEnd, nRadix);

    int nBytesRead = (int)(pEnd - pStart);
    if (nBytesRead == 0)
        return false;

    m_nGet += nBytesRead;
    return true;
}

template <typename T>
inline void CUtlBuffer::GetType(T& dest) {
    if (!IsText()) {
        GetTypeBin(dest);
    } else {
        GetTypeText(dest);
    }
}

template <typename T>
inline void CUtlBuffer::PutTypeBin(T src) {
    if (CheckPut(sizeof(T))) {
        if (!m_Byteswap.IsSwappingBytes() || (sizeof(T) == 1)) {
            *(T*)PeekPut() = src;
        } else {
            m_Byteswap.SwapBufferToTargetEndian<T>((T*)PeekPut(), &src);
        }
        m_nPut += sizeof(T);
        AddNullTermination();
    }
}

template <typename T>
inline void CUtlBuffer::PutType(T src) {
    if (!IsText()) {
        PutTypeBin(src);
    } else {
        Printf(GetFmtStr<T>(), src);
    }
}
