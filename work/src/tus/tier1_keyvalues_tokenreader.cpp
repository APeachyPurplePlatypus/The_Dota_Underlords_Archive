// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp
//      server.dll:0xbe5a00..0xbe5cc8, client.dll:0xc02ab0..0xc02d78 (CKeyValuesTokenReader::ReadToken, 712 B x2, 5 chunks)
// Reconstructed Source 2 Translation Unit: tier1/keyvalues.cpp token reader.
// Recipe: tier1 area, 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include "../../include/source2/tier1/keyvalues.h"
#include "../../include/source2/tier1/tier1_keyvalues_errorspew.h"
#include "../../include/source2/tier1/utlbuffer.h"

const char* CKeyValuesTokenReader::ReadToken(bool& wasQuoted, bool& wasConditional) { // src: server.dll:0xbe5a00, client.dll:0xc02ab0
    if (m_bHasValidToken) {
        m_bHasValidToken = false;
        wasQuoted = m_bWasQuoted;
        wasConditional = m_bWasConditional;
        return m_cBuf;
    }

    wasQuoted = false;
    m_bWasQuoted = false;
    wasConditional = false;
    m_bWasConditional = false;

    if (!m_pBuf->IsValid())
        return nullptr;

    // eat white space and comments
    while (true) {
        m_pBuf->EatWhiteSpace();
        if (!m_pBuf->IsValid())
            return nullptr;

        if (!m_pBuf->EatCPPComment())
            break;
    }

    const char* s = static_cast<const char*>(m_pBuf->PeekGet(sizeof(char), 0));
    if (!s)
        return nullptr;

    // a quoted string?
    if (*s == '\"') {
        wasQuoted = true;
        m_bWasQuoted = true;
        CUtlCharConversion* pConv = KeyValuesSystem()->GetConversionForKeyValues(m_pKeyValues->m_bHasEscapeSequences != 0);
        m_pBuf->GetDelimitedString(pConv, m_cBuf, sizeof(m_cBuf));
        ++m_nTokensRead;
        return m_cBuf;
    }

    if (*s == '{' || *s == '}' || *s == '=') {
        // it's a control char, just add this one char and stop reading
        m_cBuf[0] = *s;
        m_cBuf[1] = 0;
        m_pBuf->GetChar();
        ++m_nTokensRead;
        return m_cBuf;
    }

    // read in the token until we hit a whitespace or a control character
    bool bConditionalStart = false;
    int nCount = 0;
    bool bReportedError = false;
    while ((s = static_cast<const char*>(m_pBuf->PeekGet(sizeof(char), 0))) != nullptr) {
        // end of file
        if (*s == 0)
            break;

        // break if any control character appears in non quoted tokens
        if (*s == '\"' || *s == '{' || *s == '}' || *s == '=')
            break;

        if (*s == '[')
            bConditionalStart = true;

        if (*s == ']' && bConditionalStart) {
            wasConditional = true;
            m_bWasConditional = true;
            bConditionalStart = false;
        }

        // break on whitespace
        bool bIsWhitespace = false;
        switch (*s) {
        case ' ':
        case '\t':
        case '\n':
        case '\r':
        case '\v':
        case '\f':
            bIsWhitespace = true;
            break;
        default:
            break;
        }
        if (bIsWhitespace && !bConditionalStart)
            break;

        if (nCount < (KEYVALUES_TOKEN_SIZE - 1)) {
            m_cBuf[nCount++] = *s; // add char to buffer
        } else if (!bReportedError) {
            bReportedError = true;
            m_pErrorSpew->ReportError(" ReadToken overflow");
        }

        m_pBuf->GetChar();
    }
    m_cBuf[nCount] = 0;
    ++m_nTokensRead;
    return m_cBuf;
}
