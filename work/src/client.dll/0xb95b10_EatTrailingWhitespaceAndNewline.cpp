// src: guess - EatTrailingWhitespaceAndNewline (client.dll:0xb95b10, 316 B);
//      called by CDebugStyleBlock style-file editors (client.dll:0xb92257, 0xb98940).
// Consumes horizontal whitespace up to a newline, then if a newline is present consumes
// the newline and any following horizontal whitespace on the next line.
#include "source2/tier1/utlbuffer.h"

namespace panorama {

// src: guess - V_isspace(char) switch form matching UtlBuffer_IsWhitespace with signed char
static inline bool IsAsciiWhitespace(char c) {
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

// src: guess - consume horizontal whitespace and up to one newline plus leading whitespace (client.dll:0xb95b10, 316 B)
void EatTrailingWhitespaceAndNewline(CUtlBuffer& buf) {
    while (buf.IsValid()) {
        const char* pChar = static_cast<const char*>(buf.PeekGet(1, 0));
        if (!pChar || *pChar == '\n' || !IsAsciiWhitespace(*pChar)) {
            break;
        }
        buf.SeekGet(CUtlBuffer::SEEK_CURRENT, 1);
    }

    const char* pNewline = static_cast<const char*>(buf.PeekGet(1, 0));
    if (pNewline && *pNewline == '\n') {
        buf.SeekGet(CUtlBuffer::SEEK_CURRENT, 1);
        while (buf.IsValid()) {
            const char* pChar = static_cast<const char*>(buf.PeekGet(1, 0));
            if (!pChar || *pChar == '\n' || !IsAsciiWhitespace(*pChar)) {
                break;
            }
            buf.SeekGet(CUtlBuffer::SEEK_CURRENT, 1);
        }
    }
}

} // namespace panorama
