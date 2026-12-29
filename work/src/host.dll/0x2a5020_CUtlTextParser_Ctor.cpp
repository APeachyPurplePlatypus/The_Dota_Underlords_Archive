// src: host.dll:0x2a5020, server.dll:0xbfa450, client.dll:0xc1e3c0 (CUtlTextParser::CUtlTextParser, 287 B, 3-DLL shared)
// Source 2 Tier 1 text lexer constructor (CUtlTextParser); initializes delimiter table, token lookahead buffer,
// context stack, scratch buffer, buffer seek position, and debug name.
// Canonical recipe: area=tier1 (14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include).

#include "source2/tier1/characterset.h"
#include "source2/tier1/kv3_textparser.h"

CParserToken::CParserToken() {
    m_pString = nullptr;
    m_pStart = nullptr;
    m_pEnd = nullptr;
    m_nTokenType = -1;
    m_nLine = 0;
}

// host.dll:0x2a5020 (287 B, 3-DLL shared)
CUtlTextParser::CUtlTextParser(CUtlBuffer* pBuf, const char* pszName) {
    m_bSkipComments = true;
    m_bAllowStrings = true;
    m_bAllowEscape = true;
    m_bTrackLines = true;
    CharacterSetBuild(reinterpret_cast<characterset_t*>(m_CharDelimiters), " \t\n\r");
    m_nCurrentLine = 0;
    m_pBuffer = pBuf;
    pBuf->SeekGet(CUtlBuffer::SEEK_HEAD, 0);
    m_nCurrentLine = 1;
    m_sDebugName = pszName;
}
