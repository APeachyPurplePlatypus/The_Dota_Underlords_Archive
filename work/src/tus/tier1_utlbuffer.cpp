// tier1/utlbuffer.cpp - CUtlBuffer out-of-line members (one translation unit).
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\utlbuffer.cpp" (client.dll 0xc12123, server.dll 0xbecc73),
//      str "CUtlBuffer::VaPrintf: String overflowed buffer [%llu]\n"; public/tier1/utlbuffer.cpp (Source SDK).
//      Library range: host.dll 0x2a0290..0x2a1840, server.dll 0xbeaaf0..0xbecd00, client.dll 0xc10180..0xc12220
//      (the linker kept the members in name order).
// Recipe: tier1 area, toolset 14.29 valve /Ob3 /fp:fast.
// Byte-identical on it (both comparators, --strict-refs; h = host.dll, s = server.dll, c = client.dll):
//   CUtlBuffer(int,int,int) h 0x2a0290 s 0xbeaaf0 c 0xc10180; CUtlBuffer(const void*,int,int) h 0x2a0370 s 0xbeabd0
//   c 0xc10260; AddNullTermination h 0x2a0410 s 0xbeac70 c 0xc10300; AssumeMemory h 0x2a0490 s 0xbeacf0 c 0xc10380;
//   CheckArbitraryPeekGet h 0x2a0560 s 0xbeadc0 c 0xc10450; CheckGet h 0x2a0620 s 0xbeae80 c 0xc10510;
//   CheckPut s 0xbeaee0 c 0xc10570; EatCComment h 0x2a0680 s 0xbeaf30 c 0xc105f0; EatCPPComment h 0x2a0860
//   s 0xbeb110 c 0xc107d0; EatWhiteSpace h 0x2a0980 s 0xbeb230 c 0xc108f0; EnsureCapacity h 0x2a0a60 s 0xbeb310
//   c 0xc109d0; Get h 0x2a0b20 s 0xbeb3d0 c 0xc10a90; GetDelimitedCharInternal h 0x2a0bd0 s 0xbeb480 c 0xc10b40;
//   GetStringInternal h 0x2a0f60 s 0xbeb8e0 c 0xc10ed0; PeekGet(int,int) h 0x2a1080 s 0xbebd80 c 0xc11370;
//   PeekStringMatch h 0x2a12b0 s 0xbec0f0 c 0xc115a0; PeekWhiteSpace h 0x2a1350 s 0xbec190 c 0xc11640;
//   Printf s 0xbec2b0 c 0xc11760; Put h 0x2a1470 s 0xbec2e0 c 0xc11790; SeekPut h 0x2a16f0 s 0xbec980 c 0xc11e30;
//   SetExternalBuffer c 0xc11f20.
// Added 2026-11-29 (lib2; toolset 14.29.30148 valve /Ob3 /fp:fast, SDK text unchanged): PeekLineLength s 0xbebe10;
//   ParseToken(characterset_t*, char*, int, bool) s 0xbeba00 (4 chunks).
// Not yet matched on the recipe (bodies below are the SDK text): PutString c 0xc11cb0 and VaPrintf c 0xc12000
//   (identical without /Ob3; with it PutTabs / PutTypeBin<char> are inlined, the shipped code calls them),
//   PeekStringLength h 0x2a1110 (the shipped code calls PeekWhiteSpace, this build inlines it),
//   GetDelimitedString h 0x2a0d80 (same cause: GetStringInternal / PeekStringMatch inlined),
//   PutOverflow h 0x2a1560 (290/296 B: block placement of the inlined CUtlMemory::Grow early return).
//   See work/notes/host.dll-0x2a1560.md and work/notes/recipe-adoption-2026-11-28.md (utlbuffer.cpp matrix).

#include "../../include/source2/tier1/utlbuffer.h"
#include "../../include/source2/tier1/characterset.h"

#define UTLBUFFER_CPP_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\utlbuffer.cpp"

//-----------------------------------------------------------------------------
// constructors
//-----------------------------------------------------------------------------
CUtlBuffer::CUtlBuffer(int growSize, int initSize, int nFlags) : m_Memory(growSize, initSize), m_nError(0) {
    m_nGet = 0;
    m_nPut = 0;
    m_nTab = 0;
    m_nOffset = 0;
    m_nFlags = (unsigned char)nFlags;
    if ((initSize != 0) && !IsReadOnly()) {
        m_nMaxPut = -1;
        AddNullTermination();
    } else {
        m_nMaxPut = 0;
    }
    SetOverflowFuncs(&CUtlBuffer::GetOverflow, &CUtlBuffer::PutOverflow);
}

CUtlBuffer::CUtlBuffer(const void* pBuffer, int nSize, int nFlags)
    : m_Memory((unsigned char*)pBuffer, nSize), m_nError(0) {
    m_nGet = 0;
    m_nPut = 0;
    m_nTab = 0;
    m_nOffset = 0;
    m_nFlags = (unsigned char)nFlags;
    if (IsReadOnly()) {
        m_nMaxPut = m_nPut = nSize;
    } else {
        m_nMaxPut = -1;
        AddNullTermination();
    }
    SetOverflowFuncs(&CUtlBuffer::GetOverflow, &CUtlBuffer::PutOverflow);
}

//-----------------------------------------------------------------------------
// Attaches the buffer to external memory....
//-----------------------------------------------------------------------------
void CUtlBuffer::SetExternalBuffer(void* pMemory, int nSize, int nInitialPut, int nFlags) {
    m_Memory.SetExternalBuffer((unsigned char*)pMemory, nSize);

    // Reset all indices; we just changed memory
    m_nGet = 0;
    m_nPut = nInitialPut;
    m_nTab = 0;
    m_nError = 0;
    m_nOffset = 0;
    m_nFlags = (unsigned char)nFlags;
    if (IsReadOnly()) {
        m_nMaxPut = nSize;
    } else {
        m_nMaxPut = -1;
    }
    AddNullTermination();
}

//-----------------------------------------------------------------------------
// Assumes an external buffer but manages its deletion
//-----------------------------------------------------------------------------
void CUtlBuffer::AssumeMemory(void* pMemory, int nSize, int nInitialPut, int nFlags) {
    // Reset the internal memory
    m_Memory.AssumeMemory((unsigned char*)pMemory, nSize);
    m_nGet = 0;
    m_nPut = nInitialPut;
    m_nTab = 0;
    m_nError = 0;
    m_nOffset = 0;
    m_nFlags = (unsigned char)nFlags;
    m_nMaxPut = -1;
    AddNullTermination();
}

//-----------------------------------------------------------------------------
// Makes sure we've got at least this much memory
//-----------------------------------------------------------------------------
void CUtlBuffer::EnsureCapacity(int num) {
    // Add one extra for the null termination
    num += 1;
    if (m_Memory.IsExternallyAllocated()) {
        if (IsGrowable() && (m_Memory.NumAllocated() < num)) {
            m_Memory.ConvertToGrowableMemory(0);
        } else {
            num -= 1;
        }
    }

    m_Memory.EnsureCapacity(num);
}

//-----------------------------------------------------------------------------
// Eats whitespace
//-----------------------------------------------------------------------------
void CUtlBuffer::EatWhiteSpace() {
    if (IsText() && IsValid()) {
        while (CheckGet(sizeof(char))) {
            if (!UtlBuffer_IsWhitespace(*(const unsigned char*)PeekGet()))
                break;
            m_nGet += sizeof(char);
        }
    }
}

//-----------------------------------------------------------------------------
// Eats C++ style comments
//-----------------------------------------------------------------------------
bool CUtlBuffer::EatCPPComment() {
    if (IsText() && IsValid()) {
        // If we don't have a a c++ style comment next, we're done
        const char* pPeek = (const char*)PeekGet(2 * sizeof(char), 0);
        if (!pPeek || (pPeek[0] != '/') || (pPeek[1] != '/'))
            return false;

        // Deal with c++ style comments
        m_nGet += 2;

        // read complete line, a backslash continues it
        char cPrev = 0;
        for (char c = GetChar(); IsValid(); c = GetChar()) {
            if (c == '\n' && cPrev != '\\')
                break;
            cPrev = c;
        }
        return true;
    }
    return false;
}

//-----------------------------------------------------------------------------
// Eats C style comments, counting the lines they span
//-----------------------------------------------------------------------------
bool CUtlBuffer::EatCComment(int* pLineCount) {
    if (IsText() && IsValid()) {
        const char* pPeek = (const char*)PeekGet(2 * sizeof(char), 0);
        if (!pPeek || (pPeek[0] != '/') || (pPeek[1] != '*'))
            return false;

        if (pLineCount) {
            *pLineCount = 0;
        }
        m_nGet += 2;

        while (IsValid()) {
            pPeek = (const char*)PeekGet(2 * sizeof(char), 0);
            if (!pPeek)
                break;
            if ((pPeek[0] == '*') && (pPeek[1] == '/')) {
                m_nGet += 2;
                return true;
            }
            char c = GetChar();
            if (c == '\n' && pLineCount) {
                ++*pLineCount;
            }
        }
    }
    return false;
}

//-----------------------------------------------------------------------------
// Peeks how much whitespace to eat
//-----------------------------------------------------------------------------
int CUtlBuffer::PeekWhiteSpace(int nOffset) {
    if (!IsText() || !IsValid())
        return 0;

    while (CheckPeekGet(nOffset, sizeof(char))) {
        if (!UtlBuffer_IsWhitespace(*(unsigned char*)PeekGet(nOffset)))
            break;
        nOffset += sizeof(char);
    }

    return nOffset;
}

//-----------------------------------------------------------------------------
// Peek size of sting to come, check memory bound
//-----------------------------------------------------------------------------
int CUtlBuffer::PeekStringLength() {
    if (!IsValid())
        return 0;

    // Eat preceeding whitespace
    int nOffset = 0;
    if (IsText()) {
        nOffset = PeekWhiteSpace(nOffset);
    }

    int nStartingOffset = nOffset;

    do {
        int nPeekAmount = 128;

        // NOTE: Add 1 for the terminating zero!
        if (!CheckArbitraryPeekGet(nOffset, nPeekAmount)) {
            if (nOffset == nStartingOffset)
                return 0;
            return nOffset - nStartingOffset + 1;
        }

        const char* pTest = (const char*)PeekGet(nOffset);

        if (!IsText()) {
            for (int i = 0; i < nPeekAmount; ++i) {
                // The +1 here is so we eat the terminating 0
                if (pTest[i] == 0)
                    return (i + nOffset - nStartingOffset + 1);
            }
        } else {
            for (int i = 0; i < nPeekAmount; ++i) {
                // The +1 here is so we eat the terminating 0
                if (UtlBuffer_IsWhitespace((unsigned char)pTest[i]) || (pTest[i] == 0))
                    return (i + nOffset - nStartingOffset + 1);
            }
        }

        nOffset += nPeekAmount;

    } while (true);
}

//-----------------------------------------------------------------------------
// Peek size of line to come, check memory bound
//-----------------------------------------------------------------------------
// src: public tier1/utlbuffer.cpp CUtlBuffer::PeekLineLength; server.dll:0xbebe10 (312 B), between PeekGet and
//      PeekStringLength in the name-ordered member list; called by GetLine (0xbeb810)
int CUtlBuffer::PeekLineLength() {
    if (!IsValid())
        return 0;

    int nOffset = 0;
    int nStartingOffset = nOffset;

    do {
        int nPeekAmount = 128;

        // NOTE: Add 1 for the terminating zero!
        if (!CheckArbitraryPeekGet(nOffset, nPeekAmount)) {
            if (nOffset == nStartingOffset)
                return 0;
            return nOffset - nStartingOffset + 1;
        }

        const char* pTest = (const char*)PeekGet(nOffset);

        for (int i = 0; i < nPeekAmount; ++i) {
            // The +2 here is so we eat the terminating '\n' and 0
            if (pTest[i] == '\n' || pTest[i] == '\r')
                return (i + nOffset - nStartingOffset + 2);
            // The +1 here is so we eat the terminating 0
            if (pTest[i] == 0)
                return (i + nOffset - nStartingOffset + 1);
        }

        nOffset += nPeekAmount;

    } while (true);
}

//-----------------------------------------------------------------------------
// Reads a null-terminated string
//-----------------------------------------------------------------------------
void CUtlBuffer::GetStringInternal(char* pString, int maxLenInChars) {
    if (!IsValid()) {
        *pString = 0;
        return;
    }

    // This will include the null
    int nLen = PeekStringLength();

    if (IsText()) {
        EatWhiteSpace();
    }

    if (nLen <= 0) {
        *pString = 0;
        m_nError |= GET_OVERFLOW;
        return;
    }

    if (nLen <= maxLenInChars) {
        Get(pString, nLen - 1);
        pString[nLen - 1] = 0;
    } else {
        Get(pString, maxLenInChars - 1);
        pString[maxLenInChars - 1] = 0;
        SeekGet(SEEK_CURRENT, nLen - maxLenInChars);
    }

    // Read the terminating NULL in binary formats
    if (!IsText()) {
        if (CheckGet(sizeof(char))) {
            ++m_nGet;
        }
    }
}

//-----------------------------------------------------------------------------
// Parses the next token, given a set of character breaks to stop at
//-----------------------------------------------------------------------------
// src: public tier1/utlbuffer.cpp CUtlBuffer::ParseToken(characterset_t*, ...); server.dll:0xbeba00 (896 B, 4 chunks),
//      between GetStringInternal and PeekGet in the name-ordered member list
int CUtlBuffer::ParseToken(characterset_t* pBreaks, char* pTokenBuf, int nMaxLen, bool bParseComments) {
    pTokenBuf[0] = 0;

    // skip whitespace + comments
    while (true) {
        if (!IsValid())
            return -1;
        EatWhiteSpace();
        if (bParseComments) {
            if (!EatCPPComment())
                break;
        } else {
            break;
        }
    }

    char c = GetChar();

    // End of buffer
    if (c == 0)
        return -1;

    // handle quoted strings specially
    if (c == '\"') {
        int nLen = 0;
        while (IsValid()) {
            c = GetChar();
            if (c == '\"' || !c) {
                pTokenBuf[nLen] = 0;
                return nLen;
            }
            pTokenBuf[nLen] = c;
            if (++nLen == nMaxLen) {
                pTokenBuf[nLen - 1] = 0;
                return nMaxLen;
            }
        }

        // In this case, we hit the end of the buffer before hitting the end qoute
        pTokenBuf[nLen] = 0;
        return nLen;
    }

    // parse single characters
    if (IN_CHARACTERSET(*pBreaks, c)) {
        pTokenBuf[0] = c;
        pTokenBuf[1] = 0;
        return 1;
    }

    // parse a regular word
    int nLen = 0;
    while (true) {
        pTokenBuf[nLen] = c;
        if (++nLen == nMaxLen) {
            pTokenBuf[nLen - 1] = 0;
            return nMaxLen;
        }
        c = GetChar();
        if (!IsValid())
            break;

        if (IN_CHARACTERSET(*pBreaks, c) || c == '\"' || c <= ' ') {
            SeekGet(SEEK_CURRENT, -1);
            break;
        }
    }

    pTokenBuf[nLen] = 0;
    return nLen;
}


//-----------------------------------------------------------------------------
// Gets a delimited character
//-----------------------------------------------------------------------------
char CUtlBuffer::GetDelimitedCharInternal(CUtlCharConversion* pConv) {
    char c = GetChar();
    if (c == pConv->GetEscapeChar()) {
        int nLength = pConv->MaxConversionLength();
        if (!CheckArbitraryPeekGet(0, nLength))
            return '\0';

        c = pConv->FindConversion((const char*)PeekGet(), &nLength);
        SeekGet(SEEK_CURRENT, nLength);
    }

    return c;
}

//-----------------------------------------------------------------------------
// Reads a delimited string
//-----------------------------------------------------------------------------
void CUtlBuffer::GetDelimitedString(CUtlCharConversion* pConv, char* pString, int nMaxChars) {
    if (!IsText() || !pConv) {
        GetStringInternal(pString, nMaxChars);
        return;
    }

    if (!IsValid()) {
        *pString = 0;
        return;
    }

    EatWhiteSpace();
    if (!PeekStringMatch(0, pConv->GetDelimiter(), pConv->GetDelimiterLength())) {
        *pString = 0;
        return;
    }

    // Pull off the starting delimiter
    SeekGet(SEEK_CURRENT, pConv->GetDelimiterLength());

    int nRead = 0;
    while (IsValid()) {
        if (PeekStringMatch(0, pConv->GetDelimiter(), pConv->GetDelimiterLength())) {
            SeekGet(SEEK_CURRENT, pConv->GetDelimiterLength());
            break;
        }

        char c = GetDelimitedCharInternal(pConv);

        if (nRead < nMaxChars) {
            pString[nRead] = c;
            ++nRead;
        }
    }

    if (nRead >= nMaxChars) {
        nRead = nMaxChars - 1;
    }

    pString[nRead] = '\0';
}

//-----------------------------------------------------------------------------
// Reads a block of data from the buffer
//-----------------------------------------------------------------------------
bool CUtlBuffer::Get(void* pMem, int size) {
    if (size > 0 && CheckGet(size)) {
        memcpy(pMem, &m_Memory[m_nGet - m_nOffset], size);
        m_nGet += size;
        return true;
    }
    return false;
}

//-----------------------------------------------------------------------------
// Does the next bytes of the buffer match a pattern?
//-----------------------------------------------------------------------------
bool CUtlBuffer::PeekStringMatch(int nOffset, const char* pString, int nLen) {
    if (!CheckPeekGet(nOffset, nLen))
        return false;
    return !_V_strncmp((const char*)PeekGet(nOffset), pString, nLen);
}

//-----------------------------------------------------------------------------
// Call this to peek arbitrarily long into memory. It doesn't fail unless
// it can't read *anything* new
//-----------------------------------------------------------------------------
bool CUtlBuffer::CheckArbitraryPeekGet(int nOffset, int& nIncrement) {
    if (TellGet() + nOffset >= TellMaxPut()) {
        nIncrement = 0;
        return false;
    }

    if (TellGet() + nOffset + nIncrement > TellMaxPut()) {
        nIncrement = TellMaxPut() - TellGet() - nOffset;
    }

    // NOTE: CheckPeekGet could modify TellMaxPut for streaming files
    // We have to call TellMaxPut again here
    CheckPeekGet(nOffset, nIncrement);
    int nMaxGet = TellMaxPut() - TellGet();
    if (nMaxGet < nIncrement) {
        nIncrement = nMaxGet;
    }
    return (nIncrement != 0);
}

// Change where I'm reading
const void* CUtlBuffer::PeekGet(int nMaxSize, int nOffset) {
    if (!CheckPeekGet(nOffset, nMaxSize))
        return NULL;
    return &m_Memory[m_nGet + nOffset - m_nOffset];
}

//-----------------------------------------------------------------------------
// Change where I'm reading
//-----------------------------------------------------------------------------
void CUtlBuffer::SeekGet(SeekType_t type, int offset) {
    switch (type) {
    case SEEK_HEAD:
        m_nGet = offset;
        break;

    case SEEK_CURRENT:
        m_nGet += offset;
        break;

    case SEEK_TAIL:
        m_nGet = m_nMaxPut - offset;
        break;
    }

    if (m_nGet > m_nMaxPut) {
        m_nError |= GET_OVERFLOW;
    } else {
        m_nError &= ~GET_OVERFLOW;
        if (m_nGet < m_nOffset || m_nGet >= m_nOffset + Size()) {
            OnGetOverflow(-1);
        }
    }
}

//-----------------------------------------------------------------------------
// Writes a null-terminated string
//-----------------------------------------------------------------------------
void CUtlBuffer::PutString(const char* pString) {
    if (!IsText()) {
        if (pString) {
            // Not text? append a null at the end.
            int nLen = (int)strlen(pString) + 1;
            Put(pString, nLen * sizeof(char));
            return;
        } else {
            PutTypeBin<char>(0);
        }
    } else if (pString) {
        int nTabCount = (m_nFlags & AUTO_TABS_DISABLED) ? 0 : m_nTab;
        if (nTabCount > 0) {
            if (WasLastCharacterCR() || TellPut() == 0) {
                PutTabs();
            }

            const char* pEndl = strchr(pString, '\n');
            while (pEndl) {
                size_t nSize = (size_t)pEndl - (size_t)pString + sizeof(char);
                Put(pString, (int)nSize);
                pString = pEndl + 1;
                if (*pString) {
                    PutTabs();
                    pEndl = strchr(pString, '\n');
                } else {
                    pEndl = NULL;
                }
            }
        }
        int nLen = (int)strlen(pString);
        if (nLen) {
            Put(pString, nLen * sizeof(char));
        }
    }
}

//-----------------------------------------------------------------------------
// Writes a block of data into the buffer
//-----------------------------------------------------------------------------
void CUtlBuffer::Put(const void* pMem, int size) {
    if (size && CheckPut(size)) {
        int nIndex = m_nPut - m_nOffset;
        if (nIndex >= 0) {
            memcpy(&m_Memory[nIndex], pMem, size);
            m_nPut += size;

            AddNullTermination();
        }
    }
}

//-----------------------------------------------------------------------------
// Just like printf, writes a terminating zero in binary mode
//-----------------------------------------------------------------------------
void CUtlBuffer::Printf(const char* pFmt, ...) {
    va_list args;

    va_start(args, pFmt);
    VaPrintf(pFmt, args);
    va_end(args);
}

//-----------------------------------------------------------------------------
// VaPrintf
//-----------------------------------------------------------------------------
void CUtlBuffer::VaPrintf(const char* pFmt, va_list list) {
    char temp[8192];
    size_t nLen = (size_t)V_vsnprintf(temp, sizeof(temp), pFmt, list);
    if (nLen < sizeof(temp) - 1) {
        PutString(temp);
    } else {
        UTL_ERROR(UTLBUFFER_CPP_PATH, 0x60f, "CUtlBuffer::VaPrintf", "CUtlBuffer::VaPrintf: String overflowed buffer [%llu]\n",
                  (unsigned long long)sizeof(temp));
    }
}

//-----------------------------------------------------------------------------
// Calls the overflow functions
//-----------------------------------------------------------------------------
bool CUtlBuffer::OnPutOverflow(int nSize) {
    return (this->*m_PutOverflowFunc)(nSize);
}

bool CUtlBuffer::OnGetOverflow(int nSize) {
    return (this->*m_GetOverflowFunc)(nSize);
}

//-----------------------------------------------------------------------------
// Checks if a put is ok
//-----------------------------------------------------------------------------
bool CUtlBuffer::PutOverflow(int nSize) {
    if (m_Memory.IsExternallyAllocated()) {
        if (!IsGrowable())
            return false;

        m_Memory.ConvertToGrowableMemory(0);
    }

    while (Size() < m_nPut - m_nOffset + nSize) {
        m_Memory.Grow();
    }

    return true;
}

bool CUtlBuffer::GetOverflow(int nSize) {
    return false;
}

//-----------------------------------------------------------------------------
// Checks if a put is ok
//-----------------------------------------------------------------------------
bool CUtlBuffer::CheckPut(int nSize) {
    if ((m_nError & PUT_OVERFLOW) || IsReadOnly())
        return false;

    if ((m_nPut < m_nOffset) || (m_Memory.NumAllocated() < m_nPut - m_nOffset + nSize)) {
        if (!OnPutOverflow(nSize)) {
            m_nError |= PUT_OVERFLOW;
            return false;
        }
    }
    return true;
}

//-----------------------------------------------------------------------------
// Checks if a get is ok
//-----------------------------------------------------------------------------
bool CUtlBuffer::CheckGet(int nSize) {
    if (m_nError & GET_OVERFLOW)
        return false;

    if (TellMaxPut() < m_nGet + nSize) {
        m_nError |= GET_OVERFLOW;
        return false;
    }

    if ((m_nGet < m_nOffset) || (m_Memory.NumAllocated() < m_nGet - m_nOffset + nSize)) {
        if (!OnGetOverflow(nSize)) {
            m_nError |= GET_OVERFLOW;
            return false;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// Checks if a peek get is ok
//-----------------------------------------------------------------------------
bool CUtlBuffer::CheckPeekGet(int nOffset, int nSize) {
    if (m_nError & GET_OVERFLOW)
        return false;

    // Checking for peek can't set the overflow flag
    bool bOk = CheckGet(nOffset + nSize);
    m_nError &= ~GET_OVERFLOW;
    return bOk;
}

//-----------------------------------------------------------------------------
// Change where I'm writing
//-----------------------------------------------------------------------------
void CUtlBuffer::SeekPut(SeekType_t type, int offset) {
    int nNextPut = m_nPut;
    switch (type) {
    case SEEK_HEAD:
        nNextPut = offset;
        break;

    case SEEK_CURRENT:
        nNextPut += offset;
        break;

    case SEEK_TAIL:
        nNextPut = m_nMaxPut - offset;
        break;
    }

    // Force a write of the data
    // FIXME: We could make this more optimal potentially by writing out
    // the entire buffer if you seek outside the current range

    // NOTE: This call will write and will also seek the file to nNextPut.
    OnPutOverflow(-nNextPut - 1);
    m_nPut = nNextPut;

    AddNullTermination();
}

//-----------------------------------------------------------------------------
// Adds a null terminator, but doesn't advance the put pointer
//-----------------------------------------------------------------------------
void CUtlBuffer::AddNullTermination() {
    if (m_nPut > m_nMaxPut) {
        if (!IsReadOnly() && ((m_nError & PUT_OVERFLOW) == 0)) {
            // Add null termination value
            if (CheckPut(1)) {
                int nIndex = m_nPut - m_nOffset;
                if (nIndex >= 0) {
                    m_Memory[nIndex] = 0;
                }
            } else {
                // Restore the overflow state, it was valid before...
                m_nError &= ~PUT_OVERFLOW;
            }
        }
        m_nMaxPut = m_nPut;
    }
}
