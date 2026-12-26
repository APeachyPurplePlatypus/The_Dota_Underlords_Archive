// src: RTTI (.?AVCDebugPanelStyle@panorama@@, .?AVCDebugStyleBlock@panorama@@ in client.dll);
//      str ";{}"; calls EatTrailingWhitespaceAndNewline (0xb95b10),
//      CDebugStyleBlock::CreatePropertyRow (0xb95080), CTextEntry::SetText (0xb71c50).
//      guess: function name BPopulateStyleBlock and CSS buffer token reader helper names.
// panorama::CDebugPanelStyle::BPopulateStyleBlock (client.dll:0xb98940, 728 B):
// Reads a CSS selector, opening brace, comments/blank lines, and name:value; property
// rows from a style-file CUtlBuffer into a CDebugStyleBlock widget.
#include "source2/panorama/debug_style_block.h"
#include "source2/panorama_panel2d.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlstring.h"

namespace panorama {

// src: guess - CSS token reader helpers on CUtlBuffer (client.dll:0xb3c510, 0xb3c4f0, 0xb3c360)
bool BReadTokenUntil(CUtlBuffer& buf, char* pchOut, int nOutSize, const char* pchStopChars, int nStopChars); // src: client.dll:0xb3c510
bool BReadNextToken(CUtlBuffer& buf, char* pchOut, int nOutSize);                                            // src: client.dll:0xb3c4f0
bool BReadComment(CUtlBuffer& buf, char* pchOut, int nOutSize);                                              // src: client.dll:0xb3c360
void EatTrailingWhitespaceAndNewline(CUtlBuffer& buf);                                                       // src: client.dll:0xb95b10

// src: guess - V_isspace(char) switch form matching EatTrailingWhitespaceAndNewline (client.dll:0xb95b10)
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

class CDebugPanelStyle : public CPanel2D {
public:
    bool BPopulateStyleBlock(CUtlBuffer& buf, CDebugStyleBlock* pBlock); // src: guess - client.dll:0xb98940
};

// src: guess - client.dll:0xb98940 (728 B)
bool CDebugPanelStyle::BPopulateStyleBlock(CUtlBuffer& buf, CDebugStyleBlock* pBlock) {
    char rgchToken[2048];
    rgchToken[0] = '\0';

    static const char rgchSelectorStop[] = { ';', '{', '}' };
    if (!BReadTokenUntil(buf, rgchToken, sizeof(rgchToken), rgchSelectorStop, sizeof(rgchSelectorStop))) {
        return false;
    }

    static_cast<CTextEntry*>(pBlock->m_pSelector)->SetText(rgchToken);

    if (!BReadNextToken(buf, rgchToken, sizeof(rgchToken)) || rgchToken[0] != '{') {
        return false;
    }

    EatTrailingWhitespaceAndNewline(buf);

    while (true) {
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
            pBlock->CreatePropertyRow("", nullptr);
            continue;
        }

        if (BReadComment(buf, rgchToken, sizeof(rgchToken))) {
            pBlock->CreatePropertyRow(rgchToken, nullptr);
            EatTrailingWhitespaceAndNewline(buf);
            continue;
        }

        if (!BReadNextToken(buf, rgchToken, sizeof(rgchToken)) || rgchToken[0] == '\0') {
            return false;
        }

        if (rgchToken[0] == '}') {
            break;
        }

        CUtlString strPropName(rgchToken);

        if (!BReadNextToken(buf, rgchToken, sizeof(rgchToken)) || rgchToken[0] != ':') {
            return false;
        }

        static const char rgchValueStop[] = { ';', '{', '}' };
        if (!BReadTokenUntil(buf, rgchToken, sizeof(rgchToken), rgchValueStop, sizeof(rgchValueStop)) || rgchToken[0] == '\0') {
            return false;
        }

        pBlock->CreatePropertyRow(strPropName.Get(), rgchToken);

        if (!BReadNextToken(buf, rgchToken, sizeof(rgchToken))) {
            return false;
        }

        if (rgchToken[0] == ';') {
            EatTrailingWhitespaceAndNewline(buf);
            continue;
        }

        if (rgchToken[0] == '}') {
            break;
        }

        return false;
    }

    return true;
}

} // namespace panorama
