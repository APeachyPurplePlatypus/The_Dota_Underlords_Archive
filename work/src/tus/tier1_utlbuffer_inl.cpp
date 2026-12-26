// public/tier1/utlbuffer.h - standalone copies of the header-inline CUtlBuffer members (one translation unit).
// src: public/tier1/utlbuffer.h (Source SDK): the Get*/Put* one-liners over GetType<T> / PutType<T>, PutChar, PutPtr;
//      str "0x%p" (PutPtr), "%d" / "%u" / "%f" / "%hu" / "%hd" (GetFmtStr<T>); imp:tier0.dll!V_strtoi64 / V_strtoui64.
// The shipped modules keep one out-of-line COMDAT copy of each of these inline members; the linker placed the copy
// in whichever object it met first, so the same member sits in the library range in one module and in the game
// range in another. Functions in the game range are recorded on the game recipe
// (14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast), the others on the tier1 recipe (14.29 valve /Ob3 /fp:fast);
// the code is identical under both.
// The members are defined here because the shared header only declares them (it keeps the bodies the shipped code
// always inlines); the PutType<T> / PutTypeBin<T> copies come from the header templates by explicit instantiation.

#include "../../include/source2/tier1/utlbuffer.h"

// Text mode reads a number, not one character: the text path parses through a 64-bit unsigned
// (host.dll 0x289650: V_strtoui64, failure returns a full-width zero) and narrows the result.
unsigned char CUtlBuffer::GetUnsignedChar() {
    unsigned char c;
    if (!IsText()) {
        GetTypeBin(c);
    } else {
        uint64_t n;
        GetTypeText(n);
        c = (unsigned char)n;
    }
    return c;
}

int CUtlBuffer::GetInt() {
    int i;
    GetType(i);
    return i;
}

int64_t CUtlBuffer::GetInt64() {
    int64_t i;
    GetType(i);
    return i;
}

unsigned int CUtlBuffer::GetUnsignedInt() {
    unsigned int u;
    GetType(u);
    return u;
}

uint64_t CUtlBuffer::GetUnsignedInt64() {
    uint64_t u;
    GetType(u);
    return u;
}

void CUtlBuffer::PutChar(char c) {
    if (WasLastCharacterCR() || TellPut() == 0) {
        PutTabs();
    }
    PutTypeBin(c);
}

// Writes the pointer, not the pointed to
void CUtlBuffer::PutPtr(void* p) {
    if (!IsText()) {
        PutTypeBin(p);
    } else {
        Printf("0x%p", p);
    }
}

template void CUtlBuffer::PutTypeBin<char>(char);
template void CUtlBuffer::PutType<short>(short);
template void CUtlBuffer::PutType<unsigned short>(unsigned short);
template void CUtlBuffer::PutType<int>(int);
template void CUtlBuffer::PutType<unsigned int>(unsigned int);
template void CUtlBuffer::PutType<float>(float);
