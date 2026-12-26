// FUN_bfc440: server.dll:0xbfc440 (302 B), client.dll:0xc20420. tier1 text parser file, directly before
// UnescapeString (server.dll:0xbfc570).
// Writes pszIn into pOut wrapped in double quotes, escaping tab, newline and both quote characters; returns
// true when something was escaped or the text contains a space.
#include "../../include/source2/tier0/bufferstring.h"

// guess: name (no string or symbol names it); the inverse of UnescapeString
bool QuoteAndEscapeString(const char* pszIn, CBufferString* pOut) {
    pOut->Clear();
    pOut->Insert(0, "\"");
    bool bNeedsQuotes = false;
    for (const char* p = pszIn; *p; ++p) {
        switch (*p) {
        case '\t':
            pOut->Insert(pOut->Length(), "\\t");
            bNeedsQuotes = true;
            break;
        case '\n':
            pOut->Insert(pOut->Length(), "\\n");
            bNeedsQuotes = true;
            break;
        case '"':
            pOut->Insert(pOut->Length(), "\\\"");
            bNeedsQuotes = true;
            break;
        case '\'':
            pOut->Insert(pOut->Length(), "\\'");
            bNeedsQuotes = true;
            break;
        case ' ':
            bNeedsQuotes = true;
            // fall through
        default:
            pOut->AppendChar(*p);
            break;
        }
    }
    pOut->Insert(pOut->Length(), "\"");
    return bNeedsQuotes;
}
