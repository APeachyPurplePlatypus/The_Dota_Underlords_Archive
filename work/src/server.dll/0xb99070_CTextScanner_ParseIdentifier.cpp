// src: guess - try 5 for server.dll:0xb99070 (6-case isspace jump table + ident loop)
#include <malloc.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef stackalloc
#define stackalloc(_size) ((void*)((((uintptr_t)_alloca((((_size) + 16) + 15) & ~15)) + 16) & ~(uintptr_t)15))
#endif

class CUtlStringLocal {
public:
    void Set(const char* pszValue); // src: server.dll:0xbdc7b0 / client.dll:0xbf6f90
};

class CTextCursorParser {
public:
    const char* m_pCursor; // +0x00

    bool ParseIdentifier(CUtlStringLocal* pOut);
};

static inline bool IsWhitespace(char c) {
    switch (c) {
    case '\t':
    case '\n':
    case '\v':
    case '\f':
    case '\r':
    case ' ':
        return true;
    default:
        return false;
    }
}

static inline bool IsIdentChar(unsigned char c) {
    if (c >= 'A' && c <= 'Z') {
        return true;
    }
    if (c >= 'a' && c <= 'z') {
        return true;
    }
    if (c >= '0' && c <= '9') {
        return true;
    }
    return c == '_';
}

// src: guess - skip ASCII whitespace and copy identifier token into output string
bool CTextCursorParser::ParseIdentifier(CUtlStringLocal* pOut) {
    if (static_cast<unsigned char>(*m_pCursor - '0') <= 9) {
        return false;
    }
    while (IsWhitespace(*m_pCursor)) {
        ++m_pCursor;
    }
    const char* pStart = m_pCursor;
    while (IsIdentChar(static_cast<unsigned char>(*m_pCursor))) {
        ++m_pCursor;
    }
    size_t nLen = static_cast<size_t>(m_pCursor - pStart);
    char* pBuf = static_cast<char*>(stackalloc(nLen + 1));
    memcpy(pBuf, pStart, nLen);
    pBuf[nLen] = '\0';
    pOut->Set(pBuf);
    return true;
}
