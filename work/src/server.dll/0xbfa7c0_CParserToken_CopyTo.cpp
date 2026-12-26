// src: server.dll:0xbfa7c0 (73 B), client.dll:0xc1e730. CParserToken method next to GetString(): copies the token
// text [m_pStart, m_pEnd) into a CBufferString (tier1 text parser).
#include "../../include/source2/tier1/kv3_textparser.h"

// guess: name
void CParserToken::CopyTo(CBufferString* pOut) const {
    pOut->Set(m_pStart, static_cast<int>(m_pEnd - m_pStart));
}
