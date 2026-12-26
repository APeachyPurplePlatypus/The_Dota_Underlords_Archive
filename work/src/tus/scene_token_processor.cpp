// The tokens of the old text form of a choreo scene.
// src: public Source SDK 2013 game/shared/choreoscene.cpp / sceneimage.cpp (CSceneTokenProcessor: ParseNextToken, GetToken,
//      TokenAvailable); the error flag and the offset of the current token are new in Source 2 (server.dll:0xb142e0 prints it)
#include "source2/choreo_scene_loaders.h"

// SDK tier1/characterset.h
#define IN_CHARACTERSET(SetBuffer, character) ((SetBuffer)[(unsigned char)(character)])

const char* CSceneTokenProcessor::ParseNextToken(const char* data) {
    unsigned char c;
    const char* breaks = m_BreakSet;
    int len = 0;
    m_szToken[0] = 0;

    if (!data) {
        return nullptr;
    }

    // skip whitespace
skipwhite:
    while ((c = *data) <= ' ') {
        if (c == 0) {
            return nullptr; // end of file
        }
        data++;
    }

    // skip // comments
    if (c == '/' && data[1] == '/') {
        while (*data && *data != '\n') {
            data++;
        }
        goto skipwhite;
    }

    // handle quoted strings specially
    if (c == '"') {
        data++;
        while (1) {
            c = *data++;
            if (c == '"' || !c) {
                m_szToken[len] = 0;
                return data;
            }
            m_szToken[len] = c;
            len++;
        }
    }

    // parse single characters
    if (IN_CHARACTERSET(breaks, c)) {
        m_szToken[len] = c;
        len++;
        m_szToken[len] = 0;
        return data + 1;
    }

    // parse a regular word
    do {
        m_szToken[len] = c;
        data++;
        len++;
        c = *data;
        if (IN_CHARACTERSET(breaks, c)) {
            break;
        }
    } while (c > 32);

    m_szToken[len] = 0;
    return data;
}

// server.dll:0xb143f0 (314 B). Leaf function without unwind data: the comparators cannot record it; the disassembly is the same.
bool CSceneTokenProcessor::GetToken(bool bCrossLine) {
    if (m_bError) {
        m_szToken[0] = 0;
        return false;
    }
    if (m_pBuffer) {
        m_nCurrentOffset = m_pBuffer - m_pBufferStart;
    }
    // NOTE: bCrossLine is ignored here, as in the SDK
    m_pBuffer = ParseNextToken(m_pBuffer);
    return m_szToken[0] != 0;
}

// server.dll:0xb14550 (61 B). Leaf function, see GetToken.
bool CSceneTokenProcessor::TokenAvailable() {
    if (m_bError) {
        return false;
    }

    const char* search_p = m_pBuffer;
    while (*search_p <= 32) {
        if (*search_p == '\n') {
            return false;
        }
        search_p++;
        if (!*search_p) {
            return false;
        }
    }

    if (*search_p == ';' || *search_p == '#' || // semicolon and # is comment field
        (*search_p == '/' && *((search_p) + 1) == '/')) { // also make // a comment field
        return false;
    }
    return true;
}
